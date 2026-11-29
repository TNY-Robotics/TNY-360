#include "locomotion/providers/MPBody.hpp"
#include "settings/Settings.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"

ControlMode MPBody::getType() const
{
    return ControlMode::Body;
}

Status MPBody::setInput(const Input& input)
{
    input_data.set(input);
    return Status::Ok;
}

Status MPBody::getLastInput(Input& input)
{
    if (!input_data.get(&input))
        return Status::Failure;
    return Status::Ok;
}

Status MPBody::onCreate()
{
    rotation = Vec3f(0.f, 0.f, 0.f);
    pid_roll = PID(1.0f, 1.2f, 0.0f);
    pid_pitch = PID(1.0f, 1.2f, 0.0f);

    // Initialize kinematics engine with the right config
    kinematicsEngine = KinematicsEngine(KinematicsEngine::KinematicsConfig{
        .hip_shift_x = Settings::GetConfig().kinematics.hip_pos_x,
        .hip_shift_y = Settings::GetConfig().kinematics.hip_pos_y,
        .hip_offset = Settings::GetConfig().kinematics.hip_offset,
        .length_thigh = Settings::GetConfig().kinematics.leg_thigh_length,
        .length_calf = Settings::GetConfig().kinematics.leg_calf_length,
        .leg_inverted = {
            Robot::GetInstance().getBody().getLeg(Leg::Id::FrontLeft).isInverted(),
            Robot::GetInstance().getBody().getLeg(Leg::Id::BackLeft).isInverted(),
            Robot::GetInstance().getBody().getLeg(Leg::Id::BackRight).isInverted(),
            Robot::GetInstance().getBody().getLeg(Leg::Id::FrontRight).isInverted(),
        },
    });

    return Status::Ok;
}

Status MPBody::onReset()
{
    rotation = Vec3f(0.f, 0.f, 0.f);
    pid_roll.reset();
    pid_pitch.reset();

    return Status::Ok;
}

Status MPBody::onDestroy()
{
    return Status::Ok;
}

Status MPBody::onTick(float dt)
{
    /// Get the current state of the robot

    Quatf orientation = Robot::GetInstance().getBody().getIMU()->getOrientation();
    Input input;
    if (!input_data.get(&input))
    {
        LOG_ERROR(TAG, "Failed to get input data from threadsafe container");
        return Status::Failure;
    }

    /// 1 - Dumb gait planning

    gaitPlanner.setVelocityCommand(input.body_vel.x, input.body_vel.y, input.body_vel.z);
    
    BodyCartesianState body_state;
    if (Status err = gaitPlanner.update(dt, body_state); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Gait planner update failed with error: %s", StatusToString(err));
        return err;
    }

    /// 2 - IMU Stabilization

    const Vec3f& orient = orientation.toEulerAngles();
    rotation.x -= pid_roll.compute(0.f, orient.x, dt) * 0.01f;
    rotation.y -= pid_pitch.compute(0.f, orient.y, dt) * 0.01f;
    
    Vec3f position = Quatf::FromEulerAngles(Vec3f(-rotation.x, -rotation.y, 0.f)).rotate(input.body_pos);
    body_state.body_pos = position;
    body_state.body_rot = Vec3f(
        -rotation.x + input.body_rot.x,
        -rotation.y + input.body_rot.y,
        -rotation.z + input.body_rot.z
    );

    /// 3 - Compute IK

    BodyJointState joint_state;
    if (Status err = kinematicsEngine.computeBodyIK(body_state, joint_state); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Kinematics engine failed to compute IK with error: %s", StatusToString(err));
        return err;
    }

    /// 4 - Apply the command to the body

    if (Status err = Robot::GetInstance().getBody().applyCommand(joint_state, dt); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to apply command with error: %s", StatusToString(err));
        return err;
    }

    return Status::Ok;
}