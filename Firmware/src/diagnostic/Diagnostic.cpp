#include "diagnostic/Diagnostic.hpp"
#include "diagnostic/Diagnostic.Error.hpp"
#include "common/LED.hpp"
#include "common/I2C.hpp"
#include "common/Log.hpp"
#include "common/NVS.hpp"
#include "settings/Settings.hpp"
#include "audio/Speaker.hpp"
#include "audio/SpeakerPDM.hpp"
#include "audio/SpeakerI2S.hpp"
#include "audio/SoundMixer.hpp"
#include "audio/Microphone.hpp"
#include "drivers/CameraDriver.hpp"
#include "drivers/PowerDriver.hpp"
#include "drivers/MotorDriver.hpp"
#include "drivers/AnalogDriver.hpp"
#include "locomotion/IMU.hpp"

namespace Diagnostic
{
    static constexpr const char* TAG = "Diagnostic";
    static bool diag_mode_enabled = false;

    Status Init()
    {
        // Read NVS to set diag_mode_enabled
        NVS::Handle* nvsHandle;
        if (Status err = NVS::Open("boot", &nvsHandle); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error opening NVS 'boot' namespace : %d", err);
            Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootNamespaceOpenFailed(static_cast<int32_t>(err)));
            return Status::Failure;
        }
        if (Status err = nvsHandle->get<bool>("skip_diag", diag_mode_enabled); err != Status::Ok)
        {
            if (err == Status::NotFound)
            {
                diag_mode_enabled = false; // Default to false if the key doesn't exist
            }
            else
            {
                LOG_ERROR(TAG, "Error reading skip diagnostic flag from NVS : %d", err);
                Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootFlagReadFailed(static_cast<int32_t>(err)));
                NVS::Close(nvsHandle);
                return Status::Failure;
            }
        }
        diag_mode_enabled = !diag_mode_enabled; // Invert the flag to determine if we should enter diagnostic mode
        NVS::Close(nvsHandle);
        return Status::Ok;
    }
    
    Status Deinit()
    {
        return Status::Ok;
    }

    Status RebootInDiagnosticMode()
    {
        if (IsDiagnosticModeEnabled())
        {
            LOG_DEBUG(TAG, "RebootInDiagnosticMode called in diagnostic mode, no need to reboot");
            return Status::Ok;
        }

        NVS::Handle* nvsHandle;
        if (Status err = NVS::Open("boot", &nvsHandle); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error opening NVS 'boot' namespace : %d", err);
            Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootNamespaceOpenFailed(static_cast<int32_t>(err)));
            return Status::Failure;
        }
        // Don't skip diagnostic on next boot (false)
        bool skip_diag = false;
        if (Status err = nvsHandle->set<bool>("skip_diag", skip_diag); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error writing skip diagnostic flag to NVS : %d", err);
            Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootFlagWriteFailed(static_cast<int32_t>(err)));
            NVS::Close(nvsHandle);
            return Status::Failure;
        }
        NVS::Close(nvsHandle);
        esp_restart();
        return Status::Ok; // Will never be reached but compiler goes brrr if not here
    }

    Status RebootInNormalMode()
    {
        if (!IsDiagnosticModeEnabled())
        {
            LOG_DEBUG(TAG, "RebootInNormalMode called in normal mode, no need to reboot");
            return Status::Ok;
        }

        NVS::Handle* nvsHandle;
        if (Status err = NVS::Open("boot", &nvsHandle); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error opening NVS 'boot' namespace : %d", err);
            Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootNamespaceOpenFailed(static_cast<int32_t>(err)));
            return Status::Failure;
        }
        // Skip diagnostic on next boot (true)
        bool skip_diag = true;
        if (Status err = nvsHandle->set<bool>("skip_diag", skip_diag); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error writing skip diagnostic flag to NVS : %d", err);
            Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventBootFlagWriteFailed(static_cast<int32_t>(err)));
            NVS::Close(nvsHandle);
            return Status::Failure;
        }
        NVS::Close(nvsHandle);
        esp_restart();
        return Status::Ok; // same as above
    }

    bool IsDiagnosticModeEnabled()
    {
        return diag_mode_enabled;
    }

    namespace Check
    {
        namespace
        {
            void check_begin()
            {
                // Clear previous error events
                ::Error::ClearErrorEvents();
            }

            uint8_t check_end()
            {
                // Check if any error events were recorded
                if (::Error::GetErrorCount() <= 0)
                {
                    return 0; // No errors
                }
                // Return the most recent error event ID
                return ::Error::GetErrorEventByIndex(0).eventId;
            }
        }

        uint8_t LED()
        {
            check_begin();
            if (Status err = ::LED::Init(); err != Status::Ok) return check_end();
            // Don't deinit, if something fails bad, we want to keep the LED on for debugging
            // if (Status err = ::LED::Deinit(); err != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t I2C()
        {
            check_begin();
            if (Status status = ::I2C::Init(); status != Status::Ok) return check_end();
            // Dont try to deinit, as we are using I2C for the screen and other peripherals
            // if (Status status = ::I2C::Deinit(); status != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t Speaker()
        {
            check_begin();
            ::Speaker* s = ::Speaker::Create();
            if (s == nullptr)
            {
                LOG_ERROR(TAG, "Speaker creation returned null");
                Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventSpeakerFactoryUnavailable());
                return check_end();
            }

            {
                ::SoundMixer mixer;
                if (Status err = s->init(); err != Status::Ok)      { delete s; return check_end(); }
                if (Status err = mixer.init(s); err != Status::Ok)  { delete s; return check_end(); }
                if (Status err = mixer.deinit(); err != Status::Ok) { delete s; return check_end(); }
                if (Status err = s->deinit(); err != Status::Ok)    { delete s; return check_end(); }
            }
            delete s;
            return check_end();
        }

        uint8_t Microphone()
        {
            check_begin();
            ::Microphone* mic = ::Microphone::Create();
            if (mic == nullptr)
            {
                LOG_ERROR(TAG, "Microphone creation returned null");
                Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventMicrophoneFactoryUnavailable());
                return check_end();
            }
            if (Status err = mic->init(); err != Status::Ok) { delete mic; return check_end(); }
            if (Status err = mic->deinit(); err != Status::Ok) { delete mic; return check_end(); }
            delete mic;
            return check_end();
        }

        uint8_t Camera()
        {
            // FIXME : This diagnostic step usually fails for unknown reasons (with camera working fine in normal mode). We need to investigate this further.
            check_begin();
            ::CameraDriver cam;
            if (Status err = cam.init(); err != Status::Ok) return check_end();
            if (Status err = cam.deinit(); err != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t Laser()
        {
            check_begin();
            // TODO
            return check_end();
        }

        uint8_t IMU()
        {
            check_begin();
            ::IMU* imu = ::IMU::Create();
            if (imu == nullptr)
            {
                LOG_ERROR(TAG, "IMU creation returned null");
                Error::RegisterErrorEvent(DiagnosticErrors::ErrorEventIMUCreateFailed());
                return check_end();
            }
            if (Status err = imu->init(); err != Status::Ok)   { delete imu; return check_end(); }
            if (Status err = imu->deinit(); err != Status::Ok) { delete imu; return check_end(); }
            delete imu;
            return check_end();
        }

        uint8_t Power()
        {
            check_begin();
            if (Status err = ::PowerDriver::Init(); err != Status::Ok) return check_end();
            if (Status err = ::PowerDriver::Deinit(); err != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t MotorDriver()
        {
            check_begin();
            if (Status err = ::MotorDriver::Init(); err != Status::Ok) return check_end();
            if (Status err = ::MotorDriver::Deinit(); err != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t AnalogReader()
        {
            check_begin();
            if (Status err = ::AnalogDriver::Init(); err != Status::Ok) return check_end();
            if (Status err = ::AnalogDriver::Deinit(); err != Status::Ok) return check_end();
            return check_end();
        }

        uint8_t ControlLoop()
        {
            check_begin();
            // TODO
            return check_end();
        }

        uint8_t DecisionLoop()
        {
            check_begin();
            // TODO
            return check_end();
        }
    }
}