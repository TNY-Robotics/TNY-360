#include "locomotion/ControlLoop.hpp"
#include "locomotion/Body.Error.hpp"
#include "locomotion/providers/MPBody.hpp"
#include "locomotion/providers/MPJoint.hpp"
#include "locomotion/providers/MPMotor.hpp"
#include "locomotion/providers/MPAnimation.hpp"
#include "locomotion/providers/MPAnimation/Animations.hpp"
#include "drivers/AnalogDriver.hpp"
#include "drivers/MotorDriver.hpp"
#include "drivers/PowerDriver.hpp"
#include "common/config.hpp"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "common/Log.hpp"
#include "common/RPC.hpp"
#include "Robot.hpp"

TaskHandle_t timer_task_handle;
bool running = false;

static bool IRAM_ATTR timer_on_alarm_cb(gptimer_handle_t timer, const gptimer_alarm_event_data_t *edata, void *user_ctx)
{
    BaseType_t high_task_awoken = pdFALSE;
    vTaskNotifyGiveFromISR(timer_task_handle, &high_task_awoken);
    return (high_task_awoken == pdTRUE); // return true if a higher priority task was awoken
}

ControlLoop::ControlLoop()
    : initialized(false)
{
}

Status ControlLoop::init()
{
    // FIXME : It would really be better if we made sure everything is in DRAM
    //         to avoid cache issues and delays in the control loop when brain core is doing heavy operations

    if (initialized) return Status::Ok;

    // Configure the timer
    gptimer_config_t timer_config = {
        .clk_src = GPTIMER_CLK_SRC_DEFAULT,
        .direction = GPTIMER_COUNT_UP,
        .resolution_hz = TIMER_RESOLUTION,
        .intr_priority = 0, // Let driver choose a low priority
        .flags = {
            .intr_shared = false, // Don't share the interrupt
            .allow_pd = false, // Don't allow power down
        },
    };
    if (esp_err_t err = gptimer_new_timer(&timer_config, &timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "gptimer_new_timer failed");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerCreateFailed(err));
        return Status::Failure;
    }

    gptimer_event_callbacks_t cbs = {
        .on_alarm = timer_on_alarm_cb, // link the alarm callback
    };
    if (esp_err_t err = gptimer_register_event_callbacks(timer, &cbs, NULL); err != ESP_OK)
    {
        LOG_ERROR(TAG, "gptimer_register_event_callbacks failed");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerCallbackRegisterFailed(err));
        return Status::Failure;
    }

    gptimer_alarm_config_t alarm_config = {
        .alarm_count = TIMER_ALARM_COUNT,
        .reload_count = 0,
        .flags = {
            .auto_reload_on_alarm = true,
        },
    };
    if (esp_err_t err = gptimer_set_alarm_action(timer, &alarm_config); err != ESP_OK)
    {
        LOG_ERROR(TAG, "gptimer_set_alarm_action failed");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerAlarmConfigureFailed(err));
        return Status::Failure;
    }

    // Enable the timer
    if (esp_err_t err = gptimer_enable(timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "gptimer_enable failed");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerEnableFailed(err));
        return Status::Failure;
    }

    running = false;
    initialized = true;
    return Status::Ok;
}

Status ControlLoop::deinit()
{
    if (!initialized) return Status::InvalidState;

    // ask the control loop to stop (in case it was running)
    if (running)
    {
        if (Status err = stop(); err != Status::Ok)
        {
            return err;
        }
    }

    // disable the timer and free resources
    if (esp_err_t err = gptimer_disable(timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Error disabling Control Loop gptimer ; 0x%0X", err);
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerDisableFailed(err));
        return Status::Failure;
    }
    if (esp_err_t err = gptimer_del_timer(timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Error deleting Control Loop gptimer ; 0x%0X", err);
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerDeleteFailed(err));
        return Status::Failure;
    }

    // if there's a motion provider, remove it
    if (motion_provider != nullptr)
    {
        if (Status err = motion_provider->destroy(); err != Status::Ok)
        {
            return err;
        }
        delete motion_provider;
        motion_provider = nullptr;
    }

    initialized = false;
    return Status::Ok;
}

Status ControlLoop::start()
{
    if (!initialized) return Status::InvalidState;
    if (running) return Status::Ok;

    running = true; // allow the control loop task to run

    if (Status err = create_internal_task(); err != Status::Ok)
    {
        return err;
    }

    // STart the timer to trigger the control loop task
    if (esp_err_t err = gptimer_start(timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Error starting Control Loop timer : 0x%0X", err);
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerStartFailed(err));
        return Status::Failure;
    }

    return Status::Ok;
}


Status ControlLoop::stop()
{
    if (!initialized) return Status::InvalidState;
    if (!running) return Status::Ok;
    running = false; // ask the control loop to end

    // wait 2 control cycle to be sure the control loop is stopped
    vTaskDelay(pdMS_TO_TICKS(CONTROL_LOOP_DT_MS*2));
    
    // No need to delete the task, it will delete itself

    // stop the timer
    if (esp_err_t err = gptimer_stop(timer); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Error stopping Control Loop timer : 0x%0X", err);
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTimerStopFailed(err));
        return Status::Failure;
    }

    return Status::Ok;
}

bool ControlLoop::isRunning() const
{
    return running;
}

Status ControlLoop::setControlMode(ControlMode mode, bool force_reload)
{
    if (!initialized) return Status::InvalidState;
    if (mode < ControlMode::Unknown || mode > ControlMode::Motors) return Status::InvalidArgs;
    if (mode == control_mode && !force_reload) return Status::Ok; // no change
    
    switch (mode)
    {
        case ControlMode::Body:
            if (Status err = askMotionProvider(new MPBody()); err != Status::Ok)
                return err;
            break;
        case ControlMode::Joints:
            if (Status err = askMotionProvider(new MPJoint()); err != Status::Ok)
                return err;
            break;
        case ControlMode::Motors:
            if (Status err = askMotionProvider(new MPMotor()); err != Status::Ok)
                return err;
            break;
        default:
            if (Status err = askMotionProvider(nullptr); err != Status::Ok)
                return err;
            mode = ControlMode::Unknown; // fallback to unknown if not handled
            break;
    }

    // TODO : Add the other control modes (Legs, Motors)

    control_mode = mode;
    return Status::Ok;
}

const ControlMode& ControlLoop::getControlMode() const
{
    return control_mode;
}

float ControlLoop::enableSmooth()
{
    bool hasMotorsDisabled = false;
    for (int i = 0; i < (int)Joint::Id::Count; i++)
    {
        Joint* joint = Joint::GetJoint((Joint::Id)i);
        if (!joint) {
            LOG_ERROR(TAG, "Failed to get joint %d", i);
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventJointLookupFailed(i));
            return -1.0f;
        }
        if (!joint->isEnabled()) {
            hasMotorsDisabled = true;
            break;
        }
    }
    if (!hasMotorsDisabled)
    {
        LOG_DEBUG(TAG, "All motors are already enabled, skipping enableSmooth");
        return 0.0f;
    }

    if (Status err = Robot::GetInstance().getBody().enable(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to enable body with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventBodyEnableFailed(static_cast<int32_t>(err)));
        return -1.0f;
    }

    // Play the stand up animation
    Status err = Robot::GetInstance().getControlLoop().askMotionProvider((new MPAnimation(Animations::StandUp))->onFinished([]() {
        // When finished, set back the previous motion provider
        if (Status err = Robot::GetInstance().getControlLoop().setControlMode(Robot::GetInstance().getControlLoop().getControlMode(), true); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to set control mode back to previous motion provider after animation finished with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderRestoreFailed(static_cast<int32_t>(err)));
        }
    }));

    if (err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set motion provider to standup animation with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderSetFailed(static_cast<int32_t>(err)));
        return -1.0f;
    }

    // Calculate animation time
    float totalTime = 0.0f;
    for (const auto& frame : Animations::StandUp.frames)
    {
        totalTime += frame.duration;
    }

    return totalTime + 0.5f; // Add a small buffer time
}

float ControlLoop::disableSmooth()
{
    bool hasMotorsEnabled = false;
    for (int i = 0; i < (int)Joint::Id::Count; i++)
    {
        Joint* joint = Joint::GetJoint((Joint::Id)i);
        if (!joint) {
            LOG_ERROR(TAG, "Failed to get joint %d", i);
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventJointLookupFailed(i));
            return -1.0f;
        }
        if (joint->isEnabled()) {
            hasMotorsEnabled = true;
            break;
        }
    }
    if (!hasMotorsEnabled)
    {
        LOG_DEBUG(TAG, "All motors are already disabled, skipping disableSmooth");
        return 0.0f;
    }

    // Play the sit down animation
    Status err = Robot::GetInstance().getControlLoop().askMotionProvider((new MPAnimation(Animations::SitDown))->onFinished([]() {
        // When finished, delete all motion providers and disable the body
        if (Status err = Robot::GetInstance().getControlLoop().askMotionProvider(nullptr); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to set motion provider to null after animation finished with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderSetFailed(static_cast<int32_t>(err)));
        }
        if (Status err = Robot::GetInstance().getBody().disable(); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to disable body after animation finished with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventBodyDisableFailed(static_cast<int32_t>(err)));
        }
    }));

    if (err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set motion provider to sitdown animation with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderSetFailed(static_cast<int32_t>(err)));
        return -1.0f;
    }

    // Calculate animation time
    float totalTime = 0.0f;
    for (const auto& frame : Animations::SitDown.frames)
    {
        totalTime += frame.duration;
    }

    return totalTime + 0.5f; // Add a small buffer time
}

Status ControlLoop::askMotionProvider(MotionProvider* provider)
{
    if (!initialized) return Status::InvalidState;

    // If there's a pending motion provider, destroy it
    if (pending_motion_provider != nullptr)
    {
        pending_motion_provider->destroy();
        delete pending_motion_provider;
        pending_motion_provider = nullptr;
    }

    // Set the new motion provider as pending
    pending_motion_provider = provider;
    pending_motion_provider_flag = true;

    return Status::Ok;
}

Status ControlLoop::set_pending_motion_provider()
{
    if (!pending_motion_provider_flag) return Status::Ok; // nothing to do
    pending_motion_provider_flag = false; // reset the flag

    // if there's a motion provider, remove it
    if (motion_provider != nullptr)
    {
        if (Status err = motion_provider->destroy(); err != Status::Ok)
        {
            return err;
        }
        delete motion_provider;
        motion_provider = nullptr;
    }

    // then, add the new motion provider
    motion_provider = pending_motion_provider;
    pending_motion_provider = nullptr;
    if (motion_provider != nullptr)
    {
        if (Status err = motion_provider->create(); err != Status::Ok)
        {
            return err;
        }
    }
    // NOTE : if nullptr, will disable the body in the next control loop tick

    return Status::Ok;
}

Status ControlLoop::create_internal_task()
{
    // Create the control loop task ON REFLEX CORE
    BaseType_t err = xTaskCreatePinnedToCore([](void* PvParams){
        ControlLoop* control_loop = static_cast<ControlLoop*>(PvParams);
        running = true; // just in case, set the running flag to true (it should already be true)
        
        // Main loop
        while (running)
        {
            // wait for timer interrupt notification
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            // execute the control loop task
            control_loop->control_task();
        }

        // clean up and delete task
        running = false; // just in case
        if (timer_task_handle != nullptr)
        {
            vTaskDelete(nullptr);
            timer_task_handle = nullptr;
        }
    },  "timer_task", 8192, this, configMAX_PRIORITIES - 1, &timer_task_handle, CORE_REFLEX);

    if (err != pdPASS)
    {
        LOG_ERROR(TAG, "Failed to create timer task");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventTaskCreateFailed(err));
        // ErrorHandle(ErrorStruct::ControlLoopInitFailed);
        return Status::Failure;
    }

    return Status::Ok;
}

Status ControlLoop::control_task()
{
    /*** STATE ESTIMATION - READ ALL SENSORS ***/
    // Read the ADC channels
    if (Status err = AnalogDriver::ReadAllChannels(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Error reading all ADC channels");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventADCChannelsReadFailed(static_cast<int32_t>(err)));
    }

    // Estimate body state from new IMU and Analog data (calls Legs, Joint, IMU estimateState functions)
    if (Status err = Robot::GetInstance().getBody().estimateState(CONTROL_LOOP_DT_S); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Error estimating body state");
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventBodyStateFailed(static_cast<int32_t>(err)));
    }
    
    /*** MOTION PROVIDER EXECUTION ***/

    if (motion_provider != nullptr)
    {
        // Execute the motion provider to get the desired joint angles
        if (Status err = motion_provider->tick(CONTROL_LOOP_DT_S); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Error [%s] executing motion provider, destroying it", StatusToString(err));
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderTickFailed(static_cast<int32_t>(err)));
            motion_provider->destroy();
            delete motion_provider;
            motion_provider = nullptr;
            control_mode = ControlMode::Unknown;
        }
    }
    if (motion_provider == nullptr)
    {
        // No motion provider ? DISABLE (SAFETY FIRST)
        // NOTE : Don't disable on joint level to avoid blocking the upper layers, this is only a kernel safety
        // LOG_DEBUG(TAG, "Motion provider is nullptr, DISABLING MOTORS");
        // MotorDriver::DisableAllMotors();

        // TODO : Ok so it would be great, but there's still some weird moments in-between providers were it's null,
        //        and we don't want the obdy to fall between providers transitions
    }

    /*** SEND EVERYTHING ***/
    
    // Send the new motor values
    if (Status err = MotorDriver::SendData(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Error sending MotorDriver data with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventMotorWriteFailed(static_cast<int32_t>(err)));
        return err;
    }

    /*** OTHER TASKS ***/

    // change provider if there's a pending one
    if (Status err = set_pending_motion_provider(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Error setting pending motion provider with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventPendingProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    
    // All done, we can execute pending jobs if there's any (Handle RPC Calls)
    RPC::Process_Core1();

    return Status::Ok;
}