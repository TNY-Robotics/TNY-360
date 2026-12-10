#include "Robot.hpp"
#include "System.Error.hpp"
#include "common/Log.hpp"
#include "common/LED.hpp"
#include "settings/Settings.hpp"
#include "audio/SynthProvider.hpp"

#include "locomotion/providers/MPBody.hpp"
#include "locomotion/providers/MPAnimation.hpp"

Robot* Robot::instance = nullptr;

Robot::Robot()
{
    instance = this;
}

Status Robot::init()
{
    LOG_SCOPE(TAG, "Robot::init");

    // Note : Settings already initialized in BootManager::CheckForSpecialBoot() before

    // Initialize the LED module to diplay status
    if (Status err = LED::Init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Couldn't initialize LED module");
        Error::RegisterErrorEvent(System::ErrorEventLEDInitializationFailed(static_cast<int32_t>(err)));
        return err;
    }

    // Set purple color (init color)
    LED::SetColor(0, LED::Color(1, 0, 2), 0.1f);

    if (Status err = network_manager.init(); err != Status::Ok)
    {
        return err;
    }

    // Start network manager directly
    // WHY ? Because if something fails next, we want to be able to connect to the web interface to investigate the issue
    if (Status err = network_manager.start(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to start NetworkManager module");
        Error::RegisterErrorEvent(System::ErrorEventNetworkStartFailed(static_cast<int32_t>(err)));
        // TODO : Display error on screen
        return err;
    }

    if (Status err = ui_manager.init(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = audio_manager.init(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = body.init(); err != Status::Ok)
    {
        return err;
    }

    // Initialize the control loop
    if (Status err = control_loop.init(); err != Status::Ok)
    {
        return err;
    }

    // all good, turn orange for startup
    LED::SetColor(0, LED::Color(2, 1, 0), 0.1f);

    return Status::Ok;
}

Status Robot::start()
{
    // Start the control loop
    if (Status err = control_loop.start(); err != Status::Ok)
    {
        return err;
    }

    // NOTE : THIS DELAY IS IMPORTANT!
    // allow some time for systems to stabilize before enabling motors and everything
    // (to get motor feedback data and all that stuff)
    vTaskDelay(pdMS_TO_TICKS(500));

    // robot is ready ! Turn green (low intensity to avoid using power for nothing)
    LED::SetColor(0, LED::Color(0, 1, 0), 0.1f);
    // Set the menu to face (face only displays when everything is working)
    Menus::SetCurrentMenu(Menus::GetMenuFace());
    // Play the success jingle :)
    audio_manager.getMixer().addSoundProvider(new SynthProvider(Jingle::Success));

    return Status::Ok;
}

Status Robot::stop()
{
    // Stop the control loop
    if (Status err = control_loop.stop(); err != Status::Ok)
    {
        return err;
    }

    return Status::Ok;
}

Status Robot::deinit()
{
    // Deinitialize the control loop
    if (Status err = control_loop.deinit(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = body.deinit(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = network_manager.deinit(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = audio_manager.deinit(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = ui_manager.deinit(); err != Status::Ok)
    {
        return err;
    }

    if (Status err = Settings::Deinit(); err != Status::Ok)
    {
        return err;
    }

    return Status::Ok;
}