#include "locomotion/JointCalibration.hpp"
#include "locomotion/JointCalibration.Errors.hpp"
#include "locomotion/JointCalibration/get_feedback_noise.hpp"
#include "locomotion/JointCalibration/check_feedback_inversion.hpp"
#include "locomotion/JointCalibration/get_feedback_latency.hpp"
#include "locomotion/JointCalibration/get_deadband_size.hpp"
#include "locomotion/JointCalibration/get_physical_bound.hpp"
#include "locomotion/JointCalibration.Errors.hpp"
#include "locomotion/Joint.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"

constexpr const char* TAG = "MtrCalib";

constexpr float DC_MIN = 0.5f; // min duty cycle for servomotors (0.5ms pulse width is common for 0° rotation)
constexpr float DC_MAX = 2.5f; // max duty cycle for servomotors (2.5ms pulse width is common for 180° rotation)
constexpr float ANGLE_MIN = 0.0f; // min angle for servomotors (0° in radians)
constexpr float ANGLE_MAX = 3.14159f; // max angle for servomotors (180° in radians)

namespace JointCalibration
{
    namespace internal
    {
        bool initialized = false;

        CalibrationData calibration_data_registry[(int)Joint::Id::Count];
        CalibrationState calibration_state_registry[(int)Joint::Id::Count];
        bool calibration_data_loaded[(int)Joint::Id::Count] = { false };

        TaskHandle_t calibration_task_handle;
        NVS::Handle* nvshandle_ptr;
        Joint::Id current_calibrating_joint_id = Joint::Id::Count;

        /// @brief Creates a default *valid but not safe* calibration data for a joint based on its configuration.
        /// @param config Joint configuration
        /// @return CalibrationData object with default values
        CalibrationData create_default_calibration(JointConfig config)
        {
            const float fb_0d = config.has_feedback ? 0.5f : 0.0f;
            const float fb_180d = config.has_feedback ? 2.8f : 0.0f;
            const float dc_0d = DC_MIN;
            const float dc_180d = DC_MAX;
            const float min_stop_angle_ratio = (config.min_stop_rad - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN);
            const float max_stop_angle_ratio = (config.max_stop_rad - ANGLE_MIN) / (ANGLE_MAX - ANGLE_MIN);

            return CalibrationData{
                .dc_min = dc_0d + min_stop_angle_ratio * (dc_180d-dc_0d),
                .dc_max = dc_0d + max_stop_angle_ratio * (dc_180d-dc_0d),
                .dc_deadband = 0.01f, // around 1° of deadband
                .fb_min = fb_0d + min_stop_angle_ratio * (fb_180d-fb_0d),
                .fb_max = fb_0d + max_stop_angle_ratio * (fb_180d-fb_0d),
                .fb_noise = 0.01f, // around 1° of noise
                .fb_latency_ms = 0,
                .fb_inverted = false,
                .max_veloc = config.max_velocity_rad_s / (ANGLE_MAX - ANGLE_MIN),
                .max_accel = config.max_acceleration_rad_s2 / (ANGLE_MAX - ANGLE_MIN),
            };
        }
        
        Status save_calibration_data(Joint::Id joint)
        {
            char key[16];
            sprintf(key, "cbdt_%d", (int)joint); // calib data [number]

            const CalibrationData& calibration_data = internal::calibration_data_registry[(int)joint];
            if (Status err = nvshandle_ptr->set(key, calibration_data); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to save calibration data to NVS with error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSWriteFailed(static_cast<int32_t>(err)));
                return err;
            }

            return Status::Ok;
        }
        
        Status load_calibration_data(Joint::Id joint)
        {
            char key[16];
            sprintf(key, "cbdt_%d", (int)joint); // calib data [number]

            CalibrationData& calibration_data = internal::calibration_data_registry[(int)joint];
            if (Status err = nvshandle_ptr->get(key, calibration_data); err != Status::Ok)
            {
                LOG_WARNING(TAG, "Failed to load calibration data from NVS with error [%s]. Using default values.", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventDefaultCalibrationUsed(static_cast<uint8_t>(joint), static_cast<uint8_t>(err)));
                Joint* joint_ptr = Joint::GetJoint(joint);
                if (!joint_ptr)
                {
                    LOG_ERROR(TAG, "Failed to get joint pointer for joint [%d]. Cannot load default calibration data.", (int)joint);
                    Error::RegisterErrorEvent(ErrorEventJointUnavailable(static_cast<int32_t>(joint)));
                    return Status::NotFound;
                }
                calibration_data = create_default_calibration(joint_ptr->getConfig());
                calibration_state_registry[(int)joint].flag = CalibrationStateFlag::UNCALIBRATED;
            }
            else
            {
                calibration_state_registry[(int)joint].flag = CalibrationStateFlag::CALIBRATED;
            }

            return Status::Ok;
        }

        Status delete_calibration_data(Joint::Id joint)
        {
            char key[16];
            sprintf(key, "cbdt_%d", (int)joint); // calib data [number]
            if (Status err = nvshandle_ptr->erase(key); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to delete calibration data from NVS with error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSDeleteFailed(static_cast<int32_t>(err)));
                return err;
            }

            return Status::Ok;
        }

        Status run_calibration_sequence(CalibrationData& calibration_data, const Joint& joint)
        {
            MotorDriver::Value dc_center = (DC_MIN + DC_MAX) / 2.0f;

            AnalogDriver::Value noise_v;
            bool fb_inverted;
            float fb_latency_ms;
            float db_size;
            BoundDescription min_bound;
            BoundDescription max_bound;

            CalibrationState& current_calibration_state = internal::calibration_state_registry[(int)joint.getId()];

            LOG_SCOPE(TAG, "Starting Motor Calibration [joint_id=%d]", joint.getId());
            current_calibration_state.progress = 0.0f;

            MotorDriver::Channel motor_channel = (MotorDriver::Channel)joint.getConfig().motor_driver_index;
            AnalogDriver::Channel analog_channel = (AnalogDriver::Channel)joint.getConfig().analog_reader_index;

            // Disable all motors
            LOG_DEBUG(TAG, "Disabling all motors");
            {
                for (int i = 0; i < (int) Joint::Id::Count; i++)
                {
                    Joint* joint = Joint::GetJoint((Joint::Id)i);
                    if (joint) joint->disable();
                }
                RETURN_ON_ERROR(MotorDriver::DisableAllMotors());
                vTaskDelay(pdMS_TO_TICKS(500));
            }
            current_calibration_state.progress = 0.1f;

            // Move motor to center
            LOG_DEBUG(TAG, "Moving to center (duty cycle: %.2f)", dc_center);
            {
                RETURN_ON_ERROR(MotorDriver::SetDutyCycle(motor_channel, dc_center));
                RETURN_ON_ERROR(MotorDriver::SendData());
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
            current_calibration_state.progress = 0.2f;

            if (joint.getConfig().has_feedback)
            {
                // Get motor feedback noise
                LOG_DEBUG(TAG, "Getting feedback noise");
                {
                    FeedbackNoiseParams params;
                    if (Status err = get_feedback_noise(params, analog_channel, noise_v); err != Status::Ok)
                    {
                        // LOG_ERROR(TAG, "Feedback noise detection failed with error [%s]", ErrorToString(err));
                        // TODO : Register error event
                        //        + current_calibration_state.error_id
                        current_calibration_state.flag = CalibrationStateFlag::ERROR;
                        return Status::Unknown;
                    }
                    LOG_DEBUG(TAG, "==> Feedback noise is %.3f V", noise_v);
                }
                current_calibration_state.progress = 0.3f;

                // Check feedback inversion
                LOG_DEBUG(TAG, "Checking feedback inversion");
                {
                    FeedbackInversionParams params;
                    params.dc_center = dc_center;
                    params.dc_delta = 0.2;
                    params.fb_noise = noise_v;
                    if (Status err = check_feedback_inversion(params, motor_channel, analog_channel, fb_inverted); err != Status::Ok)
                    {
                        // LOG_ERROR(TAG, "Feedback invertion detection failed with error [%s]", ErrorToString(err));
                        // TODO : Register error event
                        //        + current_calibration_state.error_id
                        current_calibration_state.flag = CalibrationStateFlag::ERROR;
                        return Status::Unknown;
                    }
                    LOG_DEBUG(TAG, "==> Feedback inverted : %s", fb_inverted? "true": "false");
                }
                current_calibration_state.progress = 0.4f;

                // Test feedback latency
                LOG_DEBUG(TAG, "Estimating feedback latency");
                {
                    FeedbackLatencyParams params;
                    params.dc_center = dc_center;
                    params.dc_delta = 0.2;
                    params.fb_noise = noise_v;
                    params.nb_samples = 6;
                    params.nb_subsamples = 20;
                    if (Status err = get_feedback_latency(params, motor_channel, analog_channel, fb_latency_ms); err != Status::Ok)
                    {
                        // LOG_ERROR(TAG, "Feedback latency estimation failed with error [%s]", ErrorToString(err));
                        // TODO : Register error event
                        //        + current_calibration_state.error_id
                        current_calibration_state.flag = CalibrationStateFlag::ERROR;
                        return Status::Unknown;
                    }
                    LOG_DEBUG(TAG, "==> Feedback latency : %.1f ms", fb_latency_ms);
                }
                current_calibration_state.progress = 0.5f;

                // Test deadband size
                LOG_DEBUG(TAG, "Testing deadband size");
                {
                    if  (noise_v > 0.01f) // If noise > 10mV, hardcode deadband because we won't be able to detect it properly
                    {
                        LOG_WARNING(TAG, "Feedback noise is quite high (%.3f V > 10mV). Hardcoding deadband size of around 1 degree", noise_v);
                        // Error::RegisterErrorEvent(ErrorEventHighFeedbackNoise(noise_v));
                        db_size = 0.01; // around 1 degree, which is a common value for servomotors.
                    }
                    else
                    {
                        DeadbandSizeParams params;
                        params.dc_center = dc_center;
                        params.max_dc = 2.0;
                        params.fb_noise = noise_v;
                        if (Status err = get_deadband_size(params, motor_channel, analog_channel, db_size); err != Status::Ok)
                        {
                            // LOG_ERROR(TAG, "Deadband size estimation failed with error [%s]", ErrorToString(err));
                            // TODO : Register error event
                            //        + current_calibration_state.error_id
                            current_calibration_state.flag = CalibrationStateFlag::ERROR;
                            return Status::Unknown;
                        }
                    }
                    LOG_DEBUG(TAG, "==> Deadband size : %.2f ms (%.2f deg)", db_size, db_size * 90.f);
                }
            }
            current_calibration_state.progress = 0.6f;

            // Test min bound
            LOG_DEBUG(TAG, "Detecting minimum bound");
            {
                PhysicalBoundParams params;
                params.dc_center = dc_center;
                params.dc_max = 2.9;
                params.dc_min = 0.1;
                params.dc_safe = 0.3;
                params.direction = -1;
                if (Status err = get_physical_bound(params, motor_channel, analog_channel, min_bound); err != Status::Ok)
                {
                    // LOG_ERROR(TAG, "Minimum bound detection failed with error [%s]", ErrorToString(err));
                    // TODO : Register error event
                    //        + current_calibration_state.error_id
                    current_calibration_state.flag = CalibrationStateFlag::ERROR;
                    return Status::Unknown;
                }
                LOG_DEBUG(TAG, "==> Minimum bound : %.2f Duty cycle and %.2f V", min_bound.dc_value, min_bound.fb_value);
            }
            current_calibration_state.progress = 0.7f;

            // Test max bound
            LOG_DEBUG(TAG, "Detecting maximum bound");
            {
                PhysicalBoundParams params;
                params.dc_center = dc_center;
                params.dc_max = 2.9;
                params.dc_min = 0.1;
                params.dc_safe = 0.3;
                params.direction = 1;
                if (Status err = get_physical_bound(params, motor_channel, analog_channel, max_bound); err != Status::Ok)
                {
                    // LOG_ERROR(TAG, "Maximum bound detection failed with error [%s]", ErrorToString(err));
                    // TODO : Register error event
                    //        + current_calibration_state.error_id
                    current_calibration_state.flag = CalibrationStateFlag::ERROR;
                    return Status::Unknown;
                }
                LOG_DEBUG(TAG, "==> Maximum bound : %.2f Duty cycle and %.2f V", max_bound.dc_value, max_bound.fb_value);
            }
            current_calibration_state.progress = 0.8f;

            // Test max speed
            LOG_DEBUG(TAG, "Testing maximum speed");
            {
                // TODO : Implement max speed estimation (by moving between the two bounds and measuring the time)
                LOG_WARNING(TAG, "Maximum speed estimation not implemented yet, defaulting to 6.0 rad/s");
                // Error::RegisterErrorEvent(ErrorEventSpeedEstimationFallback(6.0f));
            }
            current_calibration_state.progress = 0.9f;

            LOG_DEBUG(TAG, "Calibration complete, centering motor before disabling it");
            {
                RETURN_ON_ERROR(MotorDriver::SetDutyCycle(motor_channel, dc_center))
                RETURN_ON_ERROR(MotorDriver::SendData());
                vTaskDelay(pdMS_TO_TICKS(800));
                RETURN_ON_ERROR(MotorDriver::DisableAllMotors());
            }

            // Save calibration data
            LOG_DEBUG(TAG, "Exporting calibration data");
            {
                calibration_data.dc_min = min_bound.dc_value;
                calibration_data.dc_max = max_bound.dc_value;
                calibration_data.dc_deadband = joint.getConfig().has_feedback? db_size : 0.f;
                calibration_data.fb_min = joint.getConfig().has_feedback? min_bound.fb_value : 0.f;
                calibration_data.fb_max = joint.getConfig().has_feedback? max_bound.fb_value : 0.f;
                calibration_data.fb_noise = joint.getConfig().has_feedback? noise_v : 0.f;
                calibration_data.fb_inverted = joint.getConfig().has_feedback? fb_inverted : false;
                calibration_data.fb_latency_ms = joint.getConfig().has_feedback? fb_latency_ms : 0.f;
                calibration_data.max_veloc = 0.f; // FIXME : Implement max speed estimation
                calibration_data.max_accel = 0.f; // FIXME : Implement max acceleration estimation
            }
            current_calibration_state.progress = 1.0f;

            // NOTE : Not setting "Calibrated" here, because we still need to save it in the parent function
            // current_calibration_state.flag = CalibrationStateFlag::CALIBRATED;

            return Status::Ok;
        }
    }

    
    Status Init(Joint::Id joint)
    {
        if (!internal::initialized)
        {
            // First initialize the NVS handle
            if (Status err = NVS::Init(); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to initialize NVS. Error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSInitFailed(static_cast<int32_t>(err)));
                return err;
            }
            if (Status err = NVS::Open("MtrCalib", &internal::nvshandle_ptr); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to open NVS namespace. Error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSOpenFailed(static_cast<int32_t>(err)));
                return err;
            }

            // Set all joints to uncalibrated state
            for (int i = 0; i < (int)Joint::Id::Count; i++)
            {
                internal::calibration_state_registry[i].flag = CalibrationStateFlag::UNCALIBRATED;
                internal::calibration_state_registry[i].progress = 0.0f;
                internal::calibration_state_registry[i].error_id = 0;
            }

            internal::initialized = true;
        }

        // Now that we are initialized, load the calibration data for the specified joint
        if (joint >= Joint::Id::Count) return Status::InvalidArgs;

        if (Status err = internal::load_calibration_data(joint); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to load calibration data for joint [%d]. Error [%s]", (int)joint, StatusToString(err));
            Error::RegisterErrorEvent(ErrorEventCalibrationNVSReadFailed(static_cast<int32_t>(err)));
            return err;
        }

        return Status::Ok;
    }

    Status Deinit()
    {
        if (!internal::initialized) return Status::Ok;

        // Close the NVS handle
        NVS::Close(internal::nvshandle_ptr);

        internal::nvshandle_ptr = nullptr;
        internal::initialized = false;
        return Status::Ok;
    }

    Status StartJointCalibration(Joint::Id joint_id)
    {
        if (!internal::initialized) return Status::InvalidState;
        if (joint_id >= Joint::Id::Count) return Status::InvalidArgs;
        if (internal::calibration_task_handle)
            return Status::InvalidState; // Calibration already running

        Joint* joint_ptr = Joint::GetJoint(joint_id);
        if (!joint_ptr)
        {
            LOG_ERROR(TAG, "Failed to get joint pointer for joint [%d]. Cannot start calibration.", (int)joint_id);
            Error::RegisterErrorEvent(ErrorEventJointUnavailable(static_cast<int32_t>(joint_id)));
            return Status::NotFound;
        }

        if (!joint_ptr->getConfig().has_mechanical_stops)
        {
            LOG_ERROR(TAG, "Joint [%d] does not have mechanical stops. Calibration isn't available.", (int)joint_id);
            Error::RegisterErrorEvent(ErrorEventMechanicalStopsMissing(static_cast<int32_t>(joint_id)));
            return Status::Failure;
        }

        CalibrationState& current_calibration_state = internal::calibration_state_registry[(int)joint_id];
        
        LOG_INFO(TAG, "Starting joint calibration");
        current_calibration_state.flag = CalibrationStateFlag::CALIBRATING;
        current_calibration_state.progress = 0.0f;
        current_calibration_state.error_id = 0;

        // Set the current calibrating joint id for reference in the task
        internal::current_calibrating_joint_id = joint_id;

        BaseType_t ret = xTaskCreatePinnedToCore([](void* param) {
            Joint::Id joint_id = internal::current_calibrating_joint_id; // copy from internal variable (safer)
            Joint* joint_ptr = Joint::GetJoint(joint_id);
            
            ControlLoop& ctrl = Robot::GetInstance().getControlLoop();
            bool wasRunning = ctrl.isRunning();

            if (!joint_ptr)
            {
                LOG_ERROR(TAG, "Failed to get joint pointer for joint [%d]. Cannot start calibration.", (int)joint_id);
                Error::RegisterErrorEvent(ErrorEventJointUnavailable(static_cast<int32_t>(joint_id)));
                goto task_cleanup;
            }

            // Stop the control loop and take over for the calibration
            if (wasRunning)
            {
                LOG_DEBUG(TAG, "Disabling control loop");
                if (Status err = ctrl.stop(); err != Status::Ok)
                {
                    LOG_ERROR(TAG, "Failed to stop control loop for motor calibration. Error [%s]", StatusToString(err));
                    Error::RegisterErrorEvent(ErrorEventControlLoopStopFailed(static_cast<int32_t>(err)));
                    goto task_cleanup;
                }
            }

            // disable all joints for safety
            for (int i = 0; i < (int)Joint::Id::Count; i++)
            {
                Joint* joint = Joint::GetJoint((Joint::Id)i);
                if (joint) joint->disable();
            }

            {
                // Local copy of the current calibration
                CalibrationData calib_data = internal::calibration_data_registry[(int)joint_id];
                Status err = internal::run_calibration_sequence(calib_data, *joint_ptr);

                // Disable motor for safety
                joint_ptr->disable(); // don't care about return value or error here

                if (err != Status::Ok)
                {
                    LOG_ERROR(TAG, "Joint calibration failed with error [%s]", StatusToString(err));
                    Error::RegisterErrorEvent(ErrorEventCalibrationSequenceFailed(static_cast<int32_t>(err)));
                    // Error state and error_id have already been set in the calibration sequence function
                    goto task_cleanup;
                }
                else
                {
                    LOG_INFO(TAG, "Joint calibrated, saving calibration data");

                    // Save the calibration data to NVS
                    internal::calibration_data_registry[(int)joint_id] = calib_data;
                    if (Status err = internal::save_calibration_data(joint_id); err != Status::Ok)
                    {
                        LOG_ERROR(TAG, "Failed to save calibration data to NVS. Error [%s]", StatusToString(err));
                        Error::RegisterErrorEvent(ErrorEventCalibrationNVSWriteFailed(static_cast<int32_t>(err)));
                        internal::calibration_state_registry[(int)joint_id].flag = CalibrationStateFlag::ERROR;
                        // TODO : Register error event
                        //        + current_calibration_state.error_id
                    }
                    else
                    {
                        LOG_INFO(TAG, "Joint calibration completed successfully");
                        internal::calibration_state_registry[(int)joint_id].flag = CalibrationStateFlag::CALIBRATED;
                        // All good :)
                    }
                }
            }

            // Restart the control loop (back to normal operation)
            if (wasRunning)
            {
                LOG_DEBUG(TAG, "Restarting control loop");
                if (Status err = Robot::GetInstance().getControlLoop().start(); err != Status::Ok)
                {
                    LOG_ERROR(TAG, "Failed to start control loop after motor calibration. Error [%s]", StatusToString(err));
                    Error::RegisterErrorEvent(ErrorEventControlLoopStartFailed(static_cast<int32_t>(err)));
                    goto task_cleanup;
                }
            }

task_cleanup:
            // clean up task
            internal::calibration_task_handle = nullptr;
            internal::current_calibrating_joint_id = Joint::Id::Count;
            vTaskDelete(nullptr);
        }, "MotorCalib", 4096, nullptr, tskIDLE_PRIORITY + 1, &internal::calibration_task_handle, CORE_BRAIN);

        if (ret != pdPASS)
        {
            LOG_ERROR(TAG, "Failed to create calibration task");
            Error::RegisterErrorEvent(ErrorEventCalibrationTaskCreateFailed(ret));
            internal::calibration_task_handle = nullptr;
            internal::current_calibrating_joint_id = Joint::Id::Count;
            return Status::NoMemory;
        }

        return Status::Ok;
    }

    Status StopJointCalibration()
    {
        if (!internal::initialized) return Status::InvalidState;
        
        if (!internal::calibration_task_handle)
        {
            LOG_WARNING(TAG, "StopJointCalibration called but no calibration is currently running");
            Error::RegisterErrorEvent(ErrorEventCalibrationNotRunning());
            return Status::Ok;
        }

        internal::calibration_task_handle = nullptr;
        internal::current_calibrating_joint_id = Joint::Id::Count;
        vTaskDelete(internal::calibration_task_handle);

        // Disable all the motors for safety
        for (int i = 0; i < (int)Joint::Id::Count; i++)
        {
            Joint* joint = Joint::GetJoint((Joint::Id)i);
            if (joint) joint->disable();
        }

        return Status::Ok;
    }

    const CalibrationState& GetJointCalibrationState(Joint::Id joint_id)
    {
        return internal::calibration_state_registry[(int)joint_id];
    }

    const CalibrationData& GetJointCalibrationData(Joint::Id joint)
    {
        return internal::calibration_data_registry[(int)joint];
    }

    Status SetJointCalibrationData(Joint::Id joint, CalibrationData& data, bool save)
    {
        if (!internal::initialized) return Status::InvalidState;
        if (joint >= Joint::Id::Count) return Status::InvalidArgs;

        internal::calibration_data_registry[(int)joint] = data;
        internal::calibration_state_registry[(int)joint].flag = CalibrationStateFlag::CALIBRATED;
        internal::calibration_state_registry[(int)joint].progress = 1.0f;
        internal::calibration_state_registry[(int)joint].error_id = 0;

        if (save)
        {
            if (Status err = internal::save_calibration_data(joint); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to save calibration data to NVS with error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSWriteFailed(static_cast<int32_t>(err)));
                return err;
            }
        }
        return Status::Ok;
    }

    Status DeleteJointCalibrationData(Joint::Id joint, bool save)
    {
        if (!internal::initialized) return Status::InvalidState;
        if (joint >= Joint::Id::Count) return Status::InvalidArgs;
        
        Joint* joint_ptr = Joint::GetJoint(joint);
        if (!joint_ptr)
        {
            LOG_ERROR(TAG, "Failed to get joint pointer for joint [%d]. Cannot delete calibration data.", (int)joint);
            Error::RegisterErrorEvent(ErrorEventJointUnavailable(static_cast<int32_t>(joint)));
            return Status::NotFound;
        }

        internal::calibration_data_registry[(int)joint] = internal::create_default_calibration(joint_ptr->getConfig());
        internal::calibration_state_registry[(int)joint].flag = CalibrationStateFlag::UNCALIBRATED;
        internal::calibration_state_registry[(int)joint].progress = 0.0f;
        internal::calibration_state_registry[(int)joint].error_id = 0;

        if (save)
        {
            if (Status err = internal::delete_calibration_data(joint); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to delete calibration data from NVS with error [%s]", StatusToString(err));
                Error::RegisterErrorEvent(ErrorEventCalibrationNVSDeleteFailed(static_cast<int32_t>(err)));
                return err;
            }
        }
        return Status::Ok;
    }
}