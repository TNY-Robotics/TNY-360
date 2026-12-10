#include "boot/MenuBootDiagnostic.hpp"
#include "System.Error.hpp"
#include "ui/Icons.hpp"
#include "ui/Draw.hpp"
#include "common/config.hpp"
#include "common/NVS.hpp"
#include "common/Log.hpp"
#include "settings/Settings.hpp"
#include "drivers/MotorDriver.hpp"
#include "ui/Animations.hpp"

MenuBootDiagnostic::MenuBootDiagnostic(NetworkManager* networkManager)
    : Menu("Diagnostic"),
    phone_spawn((uint8_t*)Animation::PhoneQRSpawn, 7, 0, 0, 64, 64, false, false),
    phone_scan((uint8_t*)Animation::PhoneQRScan, 15, 0, 0, 64, 64, false, false),
    phone_connected((uint8_t*)Animation::PhoneQRConnected, 6, 0, 0, 64, 64, false, false),
    qr_code(nullptr, 64, 0, 64, 64),
    networkManager(networkManager)
    {
        refresh_rate = Settings::GetConfig().screen.refresh_rate;

        char wifi_str[128];
        if (strlen(Settings::GetConfig().wifi.ap_password) > 0)
        {
            snprintf(wifi_str, sizeof(wifi_str), "WIFI:S:%s;T:WPA;P:%s;;", Settings::GetConfig().wifi.ap_ssid, Settings::GetConfig().wifi.ap_password);
        }
        else
        {
            snprintf(wifi_str, sizeof(wifi_str), "WIFI:S:%s;T:nopass;;", Settings::GetConfig().wifi.ap_ssid);
        }
        qr_code.setData(wifi_str);
    }

bool MenuBootDiagnostic::onBack()
{
    return false;
}

bool MenuBootDiagnostic::onSelect()
{
    return false;
}

bool MenuBootDiagnostic::onNext()
{
    return false;
}

bool MenuBootDiagnostic::onPrev()
{
    return false;
}


void MenuBootDiagnostic::onShow()
{
    triggerRender();
}

void MenuBootDiagnostic::onHide()
{ 
}

void MenuBootDiagnostic::onRender()
{
    if (spawning)
    {
        phone_spawn.render();
    }
    else
    {
        if (connected)
        {
            phone_connected.render();
        }
        else
        {
            phone_scan.render();
        }
    }
    qr_code.render();
}

void MenuBootDiagnostic::onUpdate()
{
    if (spawning)
    {
        phone_spawn.update();
        triggerRender();
        if (phone_spawn.isFinished())
        {
            spawning = false;
            scan_delay = 1 * refresh_rate; // 1s
        }
    }
    else
    {
        if (connected)
        {
            phone_connected.update();
            triggerRender();
        }
        else
        {
            if (scan_delay > 0)
            {
                scan_delay--;
                if (scan_delay == 0)
                {
                    phone_scan.setFrameIndex(0);
                }
            }
            else
            {
                phone_scan.update();
                triggerRender();
                if (phone_scan.isFinished())
                {
                    scan_delay = 2 * refresh_rate; // 2s
                }
            }
        }
    }

    if (networkManager)
    {
        uint8_t nb_clients = networkManager->getWebSocket().getNbClients();
        if (nb_clients > 0)
        {
            if (!connected)
            {
                connected = true;
                
                // At this point, the client is on the web portal (diagnostic page).
                // We can assume he's gonna launch the diagnostic test, so clear the verification step in NVS to allow normal boot next time.
                // Everything is setup, skip verification on next boots
                NVS::Handle* nvsHandle;
                if (Status err = NVS::Open("boot", &nvsHandle); err != Status::Ok)
                {
                    LOG_ERROR(TAG, "Error opening NVS 'boot' namespace : %d", err);
                    Error::RegisterErrorEvent(System::ErrorEventBootNamespaceOpenFailed(static_cast<int32_t>(err)));
                    return;
                }
                bool skip_diag = true;
                if (Status err = nvsHandle->set<bool>("skip_diag", skip_diag); err != Status::Ok)
                {
                    LOG_ERROR(TAG, "Error writing skip diagnostic flag to NVS : %d", err);
                    Error::RegisterErrorEvent(System::ErrorEventBootFlagWriteFailed(static_cast<int32_t>(err)));
                }
                NVS::Close(nvsHandle);
            }
        }
    }
}
