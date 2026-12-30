#include "locomotion/providers/MPMotor.hpp"
#include "locomotion/Joint.Error.hpp"
#include "settings/Settings.hpp"
#include "drivers/MotorDriver.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"

MPMotor::MPMotor()
{
    // Initialize the thread-safe input data
    if (Status err = input_data.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to init input threadsafe with error: %s", StatusToString(err));
        // Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
    }
}

Status MPMotor::setInput(const MPMotor::Input& input)
{
    if (Status err = input_data.set(input); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPMotor::setMotorDutyCycle(Joint::Id joint_id, float duty_cycle)
{
    if (joint_id >= Joint::Id::Count)
    {
        LOG_ERROR(TAG, "Invalid joint ID: %d", static_cast<int>(joint_id));
        return Status::InvalidArgs;
    }

    Input in = getLastInput(); // local copy
    in.motors_pwm[static_cast<size_t>(joint_id)] = duty_cycle; // set new data
    if (Status err = input_data.set(in); err != Status::Ok) // send
    {
        LOG_ERROR(TAG, "Failed to set input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

MPMotor::Input MPMotor::getLastInput()
{
    return input; // FIXME : This could be invalid (we updated in one core, and read at the same time in an other)
}

Status MPMotor::onCreate()
{
    onReset();
    
    return Status::Ok;
}

Status MPMotor::onReset()
{
    // Init the command to the current joint angles (avoids sudden jumps)
    Input in;
    for (size_t i = 0; i < 14; ++i)
    {
        Joint* joint = Joint::GetJoint(static_cast<Joint::Id>(i));
        if (!joint)
        {
            LOG_ERROR(TAG, "Failed to get joint %zu", i);
            Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(Status::NotFound)));
            return Status::NotFound;
        }
        Status err = MotorDriver::GetDutyCycle(joint->getConfig().motor_driver_index, in.motors_pwm[i]);
        if (err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to get joint %zu current PWM value in onReset() call", i);
            // TODO : Register error event
            return Status::Failure;
        }
    }
    input_data.set(in);

    return Status::Ok;
}

Status MPMotor::onDestroy()
{
    if (Status err = input_data.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinit input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPMotor::onTick(float dt)
{
    input_data.get(&input); // get new input if any

    // Set all PWMs
    for (size_t i = 0; i < static_cast<size_t>(Joint::Id::Count); i++)
    {
        // Get joint + joint's MotorDriver channel
        Joint* j = Joint::GetJoint(static_cast<Joint::Id>(i));
        if (!j)
        {
            LOG_ERROR(TAG, "Couldn't get joint %zu during onTick call", i);
            // TODO : Register error event
            continue;
        }

        // Set PWM
        Status err = MotorDriver::SetDutyCycle(j->getConfig().motor_driver_index, input.motors_pwm[i]);
        if (err != Status::Ok)
        {
            LOG_ERROR(TAG, "Couldn't set duty cycle %f for joint %zu during onTick call, error [%s]", input.motors_pwm[i], i, StatusToString(err));
            // TODO : Register error event
        }
    }

    // Send (apply_command() call, but at a lower level)
    if (Status err = MotorDriver::SendData(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Error [%s] executing onTick() / MotorDriver::SendData()", StatusToString(err));
        // TODO : Register error event
    }

    return Status::Ok;
}