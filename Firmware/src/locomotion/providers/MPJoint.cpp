#include "locomotion/providers/MPJoint.hpp"
#include "locomotion/Joint.Error.hpp"
#include "settings/Settings.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"

MPJoint::MPJoint()
{
    // Initialize the thread-safe input data
    if (Status err = input_data.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to init input threadsafe with error: %s", StatusToString(err));
        // Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
    }
}

Status MPJoint::setInput(const MPJoint::Input& input)
{
    if (Status err = input_data.set(input); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPJoint::setJointTargetAngle(Joint::Id joint_id, float angle_rad)
{
    if (joint_id >= Joint::Id::Count)
    {
        LOG_ERROR(TAG, "Invalid joint ID: %d", static_cast<int>(joint_id));
        return Status::InvalidArgs;
    }

    Input in = getLastInput(); // local copy
    in.joint_angles_rad[static_cast<size_t>(joint_id)] = angle_rad; // set new data
    if (Status err = input_data.set(in); err != Status::Ok) // send
    {
        LOG_ERROR(TAG, "Failed to set input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

MPJoint::Input MPJoint::getLastInput()
{
    return input; // FIXME : This could be invalid (we updated in one core, and read at the same time in an other)
}

Status MPJoint::onCreate()
{
    onReset();
    
    return Status::Ok;
}

Status MPJoint::onReset()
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
        in.joint_angles_rad[i] = joint->getCurrentAngle();
    }
    input_data.set(in);

    return Status::Ok;
}

Status MPJoint::onDestroy()
{
    if (Status err = input_data.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinit input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPJoint::onTick(float dt)
{
    BodyJointState joint_state;

    input_data.get(&input); // get new input if any

    for (size_t i = 0; i < 12; ++i)
    {
        joint_state.leg_joints[i / 3].joint_angles_rad[i % 3] = input.joint_angles_rad[i];
    }
    joint_state.ear_l_rad = input.joint_angles_rad[static_cast<uint8_t>(Joint::Id::EarLeft)];
    joint_state.ear_r_rad = input.joint_angles_rad[static_cast<uint8_t>(Joint::Id::EarRight)];

    if (Status err = Robot::GetInstance().getBody().applyCommand(joint_state, dt); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to apply command with error: %s", StatusToString(err));
        // Error::RegisterErrorEvent(JointErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }

    return Status::Ok;
}