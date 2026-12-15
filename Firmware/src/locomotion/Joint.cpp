#include "locomotion/Joint.hpp"
#include "locomotion/Joint.Error.hpp"
#include "common/config.hpp"
#include "common/Log.hpp"
#include "locomotion/JointCalibration.hpp"
#include <algorithm> // For std::clamp

Joint* Joint::joints[static_cast<size_t>(Joint::Id::Count)] = { nullptr }; // Static array to hold Joint instances

namespace
{
    void stepMotionProfile(float& pos, float& vel, float target, float v_max, float a_max, float dt)
    {
        if (dt <= 0.0f) return;

        const float error = target - pos;
        const float abs_error = std::fabs(error);

        // Stop if near the target and velocity is low enough
        if (abs_error < 1e-4f && std::fabs(vel) < 1e-3f)
        {
            pos = target;
            vel = 0.0f;
            return;
        }

        // Minimum distance required to stop the joint given its current velocity and maximum acceleration
        // d_stop = v^2 / (2 * a_max)
        const float stopping_dist = (vel * vel) / (2.0f * a_max);

        // Determine the desired acceleration direction
        float desired_dir = (error >= 0.0f) ? 1.0f : -1.0f;
        float accel_cmd = desired_dir * a_max;

        // If we are moving toward the target but the stopping distance exceeds the remaining distance,
        // apply maximum deceleration opposite to the current velocity.
        const bool moving_toward_target = (vel * error) > 0.0f;
        if (moving_toward_target && stopping_dist >= abs_error)
        {
            accel_cmd = (vel > 0.0f) ? -a_max : a_max;
        }

        // Integration of velocity and then clamped to [-v_max, +v_max]
        float next_vel = std::clamp(vel + accel_cmd * dt, -v_max, v_max);

        // If we were braking and the speed changes sign before reaching the target,
        // we avoid oscillation around zero on this step
        if (moving_toward_target && stopping_dist >= abs_error && (vel * next_vel) < 0.0f)
            next_vel = 0.0f;

        const float next_pos = pos + next_vel * dt;

        // If we cross the target, just snap to it
        const bool crossed_target =
            (error > 0.0f && next_pos >= target) ||
            (error < 0.0f && next_pos <= target);

        if (crossed_target)
        {
            pos = target;
            vel = 0.0f;
        }
        else
        {
            pos = next_pos;
            vel = next_vel;
        }
    }
}

Joint* Joint::GetJoint(Joint::Id id)
{
    if (id >= Joint::Id::Count) return nullptr;
    return joints[(int)id];
}

// FIXME : This is a good start, but to really be precise and adapt to all motors,
//         We should detect the max speed and acceleration when calibrating the motor,
//         and use these values with a safety coefficient (0.75 for speed, 0.5 for acceleration)
//         To avoid overshooting, current spikes, and other bad bad things.

constexpr float MOTOR_VELOCITY = 5.0f; // rad/s
constexpr float MOTOR_ACCELERATION = 10.0f; // rad/s^2

/// CLASS Joint

Joint::Joint(Joint::Id id, JointConfig config)
    : id(id), config(config)
{
    motor_controller = MotorController(
        (uint8_t) id,
        (MotorDriver::Channel)config.motor_driver_index,
        (AnalogDriver::Channel)config.analog_reader_index
    );
}

Status Joint::init()
{
    // Register this joint instance
    // NOTE : Don't move this in the constructor, as we can have copy/move operations in constructors arguments (yes, that will be horrible to debug)
    joints[(int)id] = this;

    // init/Load the calibration data
    if (Status err = JointCalibration::Init(this->id); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize JointCalibration module with error [%s]", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventCalibrationInitFailed(static_cast<int32_t>(err)));
        return err;
    }

    // init the motor controller
    if (Status err = motor_controller.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize motor controller for joint %d with error [%s]", id, StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotorControllerInitFailed(static_cast<int32_t>(err)));
        return err;
    }

    // Disable the motor initially
    if (Status err = disable(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to disable motor controller for joint %d with error [%s]", id, StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotorControllerDisableFailed(static_cast<int32_t>(err)));
        return err;
    }
    
    return Status::Ok;
}

Status Joint::deinit()
{
    return motor_controller.deinit();
}

Status Joint::estimateState(float dt)
{
    float last_model_angle_rad = model_angle_rad; // for kalman filter prediction

    // Get max accel and velocity from config/calibration
    const float v_calib = JointCalibration::GetJointCalibrationData(id).max_veloc;
    const float a_calib = JointCalibration::GetJointCalibrationData(id).max_accel;
    const float v_max = v_calib > 1e-4f ? v_calib : config.max_velocity_rad_s;
    const float a_max = a_calib > 1e-4f ? a_calib : config.max_acceleration_rad_s2;

    // Update internal motor model
    stepMotionProfile(model_angle_rad, model_velocity_rad_s, target_angle_rad, v_max, a_max, dt);

    // Update from "sensors"
    if (config.has_feedback)
    {
        // Get the raw feedback from the motor controller
        if (Status err = get_motor_position(feedback_angle_rad); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to get motor position for joint %d with error [%s]", id, StatusToString(err));
            Error::RegisterErrorEvent(JointErrors::ErrorEventPositionReadFailed(static_cast<int32_t>(err)));
            return err;
        }

        // Update the Kalman filter
        kalman_filter.Predict(model_angle_rad - last_model_angle_rad);
        filtered_angle_rad = kalman_filter.Update(feedback_angle_rad);
    }
    else // no feedback, use model as feedback and estimation
    {
        feedback_angle_rad = model_angle_rad;
        filtered_angle_rad = model_angle_rad;
    }

    // FIXME : TEMPORARY : debug for future force estimation
    if (Joint::Id::FrontLeftHipPitch == id)
    {
        // Only debug for fl-hp
        printf(">model,joint:%.2f\n>filtered,joint:%.2f\n>feedback,joint:%.2f\n>target,joint:%.2f\n", RAD_TO_DEG(model_angle_rad), RAD_TO_DEG(filtered_angle_rad), RAD_TO_DEG(feedback_angle_rad), RAD_TO_DEG(target_angle_rad));
        // printf(">force:%.2f\n", RAD_TO_DEG(model_angle_rad - feedback_angle_rad));
    }

    return Status::Ok;
}

Status Joint::applyCommand(float joint_angle_rad, float dt)
{
    // Clamp the target angle to the joint limits (should already be done in the MotorController, but just in case)
    if (joint_angle_rad < config.min_angle_rad || joint_angle_rad > config.max_angle_rad)
    {
        joint_angle_rad = std::clamp(joint_angle_rad, config.min_angle_rad, config.max_angle_rad);
        // TODO : Register an error event ?
    }
    target_angle_rad = joint_angle_rad; // save the target angle for future reference

    if (!motor_controller.isEnabled())
    {
        return Status::Ok; // not enabled ? no problem
    }

    // Latency compensation
    const float latency_sec = std::max(0.0f, JointCalibration::GetJointCalibrationData(id).fb_latency_ms) * 0.001f;
    float commanded_angle_rad = model_angle_rad + model_velocity_rad_s * latency_sec / 2.0f; // Half latency because this is the total latency (command+feedback)
    commanded_angle_rad = std::clamp(commanded_angle_rad, config.min_angle_rad, config.max_angle_rad);

    // Avoid going over the target if already close to it (cancel latency compensation)
    if (std::fabs(target_angle_rad - model_angle_rad) < 1e-4f)
    {
        commanded_angle_rad = target_angle_rad;
    }

    // Move the motor to the target position
    if (Status err = set_motor_position(commanded_angle_rad); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set motor position for joint %d with error [%s]", id, StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventPositionWriteFailed(static_cast<int32_t>(err)));
        return err;
    }
    
    return Status::Ok;
}

Status Joint::enable()
{
    // FIXME : Ears control (!feedback) is fucked up, idk why yet

    if (enabled) return Status::Ok; // already enabled

    model_velocity_rad_s = 0.0f; // Reset model velocity!

    if (config.has_feedback)
    {
        // because the motor was probably disabled before,
        // model_angle may have drifted from the actual position (if the motor has been manually moved)
        // Sync all the angles to the current feedback position, and reset the Kalman filter state
        if (Status err = get_motor_position(feedback_angle_rad); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Could not get motor position for joint %d with error [%s]", id, StatusToString(err));
            Error::RegisterErrorEvent(JointErrors::ErrorEventPositionReadFailed(static_cast<int32_t>(err)));
            return err;
        }
        model_angle_rad = feedback_angle_rad;
        filtered_angle_rad = feedback_angle_rad;
        target_angle_rad = feedback_angle_rad;
        kalman_filter.ResetState(feedback_angle_rad);
        set_motor_position(feedback_angle_rad); // Actual motor sync (ask current position to avoid sudden jumps)
    }
    else
    {
        // No feedback, sync with model (best estimation we can do)
        target_angle_rad = model_angle_rad;
        feedback_angle_rad = model_angle_rad;
        filtered_angle_rad = model_angle_rad;
        kalman_filter.ResetState(model_angle_rad);
    }

    // Enable the motor
    if (Status err = motor_controller.enable(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Could not enable motor controller for joint %d with error [%s]", id, StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventControllerEnableFailed(static_cast<int32_t>(err)));
        return err;
    }

    enabled = true;
    return Status::Ok;
}

Status Joint::disable()
{
    enabled = false;
    model_velocity_rad_s = 0.0f;
    if (Status err = motor_controller.disable(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Could not disable motor controller for joint %d with error [%s]", id, StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotorControllerDisableFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

bool Joint::isEnabled() const
{
    return enabled;
}

float Joint::getTargetAngle() const
{
    return target_angle_rad;
}

float Joint::getCurrentAngle() const
{
    // FIXME : Should be the kalman filter (filtered_angle_rad), but i don't know if it works lmao
    return feedback_angle_rad;
}

Joint::Id Joint::getId() const
{
    return id;
}

const JointConfig& Joint::getConfig() const
{
    return config;
}

/// Internal

Status Joint::set_motor_position(const float& position)
{
    float position_ratio = (position - config.min_angle_rad) / (config.max_angle_rad - config.min_angle_rad);
    if (config.is_inverted) position_ratio = 1.0f - position_ratio;
    return motor_controller.setTargetPosition(position_ratio);
}

Status Joint::get_motor_position(float &result) const
{
    // if no feedback, just use the internal model
    if (!config.has_feedback)
    {
        result = model_angle_rad;
        return Status::Ok;
    }

    float position_ratio = motor_controller.getCurrentPosition();
    if (config.is_inverted) position_ratio = 1.0f - position_ratio;
    result = config.min_angle_rad + position_ratio * (config.max_angle_rad - config.min_angle_rad);
    return Status::Ok;
}