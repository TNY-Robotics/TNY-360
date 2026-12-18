#include "locomotion/providers/MPBody.hpp"
#include "locomotion/Body.Error.hpp"
#include "settings/Settings.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"

MPBody::MPBody() : gaitPlanner(), kinematicsEngine()
{
    // Initialize the thread-safe data
    if (Status err = input_data.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to init input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
    }
    if (Status err = pending_config.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to init config threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
    }

    // set default input
    input = Input{
        .body_vel = Vec3f(0.f, 0.f, 0.f),
        .body_rot = Vec3f(0.f, 0.f, 0.f),
        .body_pos = Vec3f(0.01f, 0.f, 0.12f),
    };
}

Status MPBody::setInput(const MPBody::Input& input)
{
    if (Status err = input_data.set(input); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPBody::setGaitConfig(const GaitPlanner::GaitConfig& config)
{
    if (Status err = pending_config.set(config); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to set MPBody config with error: %s", StatusToString(err));
        // TODO : Register error
        return err;
    }
    return Status::Ok;
}

MPBody::Input MPBody::getLastInput()
{
    return input; // FIXME : This could be invalid (we updated in one core, and read at the same time in an other)
}

GaitPlanner::GaitConfig MPBody::getCurrentConfig()
{
    return config; // FIXME : Same thing as above : Maybe this isn't thread safe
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

    onReset();
    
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
    if (Status err = input_data.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinit input threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    if (Status err = pending_config.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinit config threadsafe with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventMotionProviderFailed(static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status MPBody::onTick(float dt)
{
    /// Get the current state of the robot

    // Quatf orientation = Robot::GetInstance().getBody().getIMU()->getOrientation();
    
    input_data.get(&input); // get new input if any

    if (pending_config.get(&config)) // if new config, apply
    {
        gaitPlanner.setConfig(config);
    }

    /// 1 - Dumb gait planning

    gaitPlanner.setVelocityCommand(input.body_vel.x, input.body_vel.y, input.body_vel.z);
    
    BodyCartesianState body_state;
    if (Status err = gaitPlanner.update(dt, body_state); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Gait planner update failed with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventGaitPlannerFailed(static_cast<int32_t>(err)));
        return err;
    }

    /// 2 - IMU Stabilization

    // const Vec3f& orient = orientation.toEulerAngles();
    // rotation.x -= pid_roll.compute(0.f, orient.x-input.body_rot.x, dt) * 0.01f;
    // rotation.y -= pid_pitch.compute(0.f, orient.y-input.body_rot.y, dt) * 0.01f;
    
    body_state.body_pos = input.body_pos;
    body_state.body_rot = input.body_rot;
    
    // Vec3f position = Quatf::FromEulerAngles(Vec3f(-rotation.x, -rotation.y, 0.f)).rotate(input.body_pos);
    // body_state.body_pos = position;
    // body_state.body_rot = Vec3f(
    //     -rotation.x + input.body_rot.x,
    //     -rotation.y + input.body_rot.y,
    //     -rotation.z + input.body_rot.z
    // );

    /// 3 - Compute IK

    BodyJointState joint_state;
    if (Status err = kinematicsEngine.computeBodyIK(body_state, joint_state); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Kinematics engine failed to compute IK with error: %s", StatusToString(err));
        LOG_ERROR(TAG, "Body state was pos: {%f, %f, %f}, rot: {%f, %f, %f}", body_state.body_pos.x, body_state.body_pos.y, body_state.body_pos.z, body_state.body_rot.x, body_state.body_rot.y, body_state.body_rot.z);
        Error::RegisterErrorEvent(BodyErrors::ErrorEventKinematicsFailed(static_cast<int32_t>(err)));
        return err;
    }

    /// 4 - Apply the command to the body

    if (Status err = Robot::GetInstance().getBody().applyCommand(joint_state, dt); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to apply command with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventCommandApplyFailed(static_cast<int32_t>(err)));
        return err;
    }

    return Status::Ok;
}