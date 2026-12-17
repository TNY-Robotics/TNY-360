#include "locomotion/Body.hpp"
#include "locomotion/Body.Error.hpp"
#include "drivers/PowerDriver.hpp"
#include "settings/Settings.hpp"
#include "common/config.hpp"
#include "common/Log.hpp"
#include "common/RPC.hpp"
#include "Robot.hpp"

Body::Body()
{
}

Status Body::init()
{
    // Create the 4 legs
    legs[static_cast<size_t>(Leg::Id::FrontLeft)] = Leg(
        Joint(Joint::Id::FrontLeftHipRoll, Settings::GetConfig().body.leg_fl.hip_roll),      // Hip Roll
        Joint(Joint::Id::FrontLeftHipPitch, Settings::GetConfig().body.leg_fl.hip_pitch),    // Hip Pitch
        Joint(Joint::Id::FrontLeftKneePitch, Settings::GetConfig().body.leg_fl.knee_pitch),  // Knee Pitch
        Settings::GetConfig().body.leg_fl.contact_sensor_index,
        Settings::GetConfig().body.leg_fl.has_y_inverted
    );
    legs[static_cast<size_t>(Leg::Id::BackLeft)] = Leg(
        Joint(Joint::Id::BackLeftHipRoll, Settings::GetConfig().body.leg_bl.hip_roll),       // Hip Roll
        Joint(Joint::Id::BackLeftHipPitch, Settings::GetConfig().body.leg_bl.hip_pitch),     // Hip Pitch
        Joint(Joint::Id::BackLeftKneePitch, Settings::GetConfig().body.leg_bl.knee_pitch),   // Knee Pitch
        Settings::GetConfig().body.leg_bl.contact_sensor_index,
        Settings::GetConfig().body.leg_bl.has_y_inverted
    );
    legs[static_cast<size_t>(Leg::Id::BackRight)] = Leg(
        Joint(Joint::Id::BackRightHipRoll, Settings::GetConfig().body.leg_br.hip_roll),      // Hip Roll
        Joint(Joint::Id::BackRightHipPitch, Settings::GetConfig().body.leg_br.hip_pitch),    // Hip Pitch
        Joint(Joint::Id::BackRightKneePitch, Settings::GetConfig().body.leg_br.knee_pitch),  // Knee Pitch
        Settings::GetConfig().body.leg_br.contact_sensor_index,
        Settings::GetConfig().body.leg_br.has_y_inverted
    );
    legs[static_cast<size_t>(Leg::Id::FrontRight)] = Leg(
        Joint(Joint::Id::FrontRightHipRoll, Settings::GetConfig().body.leg_fr.hip_roll),     // Hip Roll
        Joint(Joint::Id::FrontRightHipPitch, Settings::GetConfig().body.leg_fr.hip_pitch),   // Hip Pitch
        Joint(Joint::Id::FrontRightKneePitch, Settings::GetConfig().body.leg_fr.knee_pitch), // Knee Pitch
        Settings::GetConfig().body.leg_fr.contact_sensor_index,
        Settings::GetConfig().body.leg_fr.has_y_inverted
    );
    // Create the ears
    ear_l = Joint(Joint::Id::EarLeft, Settings::GetConfig().body.ear_l);
    ear_r = Joint(Joint::Id::EarRight, Settings::GetConfig().body.ear_r);

    // Initialize the legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if (Status err = legs[i].init(); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to initialize leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegInitFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }

    // Initialize the ears
    if (Status err = ear_l.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize left ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarInitFailed(0, static_cast<int32_t>(err)));
        return err;
    }
    if (Status err = ear_r.init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize right ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarInitFailed(1, static_cast<int32_t>(err)));
        return err;
    }

    // Initialize the IMU
    imu = IMU::Create();
    if (imu != nullptr)
    {
        if (Status err = imu->init(); err != Status::Ok)
        {
            delete imu;
            imu = nullptr;
            LOG_ERROR(TAG, "Failed to initialize IMU with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventIMUInitFailed(static_cast<int32_t>(err)));
            return err;
        }
    }

    // Initialize the PowerDriver
    if (Status err = PowerDriver::Init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize PowerDriver with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventPowerInitFailed(static_cast<int32_t>(err)));
        return err;
    }

    // Initialize the RPC layer (for inter-core calls)
    if (Status err = RPC::Init(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to initialize RPC layer with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventRPCInitFailed(static_cast<int32_t>(err)));
        return err;
    }

    return Status::Ok;
}

Status Body::deinit()
{
    // Deinitialize the RPC layer
    if (Status err = RPC::DeInit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinitialize RPC layer with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventRPCDeinitFailed(static_cast<int32_t>(err)));
        return err;
    }

    // Deinitialize the PowerDriver
    if (Status err = PowerDriver::Deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinitialize PowerDriver with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventPowerDeinitFailed(static_cast<int32_t>(err)));
        return err;
    }

    // Deinitialize the legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if (Status err = legs[i].deinit(); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to deinitialize leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegDeinitFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }
    
    // Deinitialize the ears
    if (Status err = ear_l.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinitialize left ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarDeinitFailed(0, static_cast<int32_t>(err)));
        return err;
    }
    if (Status err = ear_r.deinit(); err != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to deinitialize right ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarDeinitFailed(1, static_cast<int32_t>(err)));
        return err;
    }

    // Deinitialize the IMU
    if (imu != nullptr)
    {
        if (Status err = imu->deinit(); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to deinitialize IMU with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventIMUDeinitFailed(static_cast<int32_t>(err)));
            return err;
        }
        delete imu;
        imu = nullptr;
    }

    return Status::Ok;
}

Status Body::estimateState(float dt)
{
    // update IMU
    if (imu != nullptr)
    {
        if (Status err = imu->estimateState(dt); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to estimate state for IMU with error: %s", StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventIMUEstimateStateFailed(static_cast<int32_t>(err)));
            return err;
        }
    }

    // update legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if (Status err = legs[i].estimateState(dt); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to estimate state for leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegEstimateStateFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }

    // update ears
    if (Status err = ear_l.estimateState(dt); err != Status::Ok) return err; // TODO : Error registration
    if (Status err = ear_r.estimateState(dt); err != Status::Ok) return err; // TODO : Error registration

    return Status::Ok;
}

Status Body::applyCommand(BodyJointState jointState, float dt)
{
    Status err;

    // update legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if ((err = legs[i].applyCommand(jointState.leg_joints[i], dt)) != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to apply command to leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegCommandApplyFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }
    
    // update ears
    if ((err = ear_l.applyCommand(jointState.ear_l_rad, dt)) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to apply command to left ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarCommandApplyFailed(0, static_cast<int32_t>(err)));
        return err;
    }
    if ((err = ear_r.applyCommand(jointState.ear_r_rad, dt)) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to apply command to right ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarCommandApplyFailed(1, static_cast<int32_t>(err)));
        return err;
    }
    return Status::Ok;
}

Status Body::enable()
{
    Status err;

    // enable legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if ((err = legs[i].enable()) != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to enable leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegEnableFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }
    
    // enable ears
    if ((err = ear_l.enable()) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to enable left ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarEnableFailed(0, static_cast<int32_t>(err)));
        return err;
    }
    if ((err = ear_r.enable()) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to enable right ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarEnableFailed(1, static_cast<int32_t>(err)));
        return err;
    }

    return Status::Ok;
}

Status Body::disable()
{
    Status err;

    // disable legs
    for (size_t i = 0; i < static_cast<size_t>(Leg::Id::Count); i++)
    {
        if ((err = legs[i].disable()) != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to disable leg %d with error: %s", i, StatusToString(err));
            Error::RegisterErrorEvent(BodyErrors::ErrorEventLegDisableFailed(static_cast<int32_t>(i), static_cast<int32_t>(err)));
            return err;
        }
    }
    
    // disable ears
    if ((err = ear_l.disable()) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to disable left ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarDisableFailed(0, static_cast<int32_t>(err)));
        return err;
    }
    if ((err = ear_r.disable()) != Status::Ok)
    {
        LOG_ERROR(TAG, "Failed to disable right ear with error: %s", StatusToString(err));
        Error::RegisterErrorEvent(BodyErrors::ErrorEventEarDisableFailed(1, static_cast<int32_t>(err)));
        return err;
    }

    return Status::Ok;
}