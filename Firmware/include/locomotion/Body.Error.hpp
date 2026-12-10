#pragma once

#include "common/Error.hpp"

namespace BodyErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
        Cleanup = 0x03,
        Locomotion = 0x04,
        Kinematics = 0x05,
    };

    enum class InitializationCodeID : uint8_t
    {
        LegInitFailed = 0x01,
        EarInitFailed = 0x02,
        IMUInitFailed = 0x03,
        PowerInitFailed = 0x04,
        RPCInitFailed = 0x05,
    };

    enum class RuntimeCodeID : uint8_t
    {
        IMUEstimateStateFailed = 0x01,
        LegEstimateStateFailed = 0x02,
        LegCommandApplyFailed = 0x03,
        EarCommandApplyFailed = 0x04,
        LegEnableFailed = 0x05,
        EarEnableFailed = 0x06,
        LegDisableFailed = 0x07,
        EarDisableFailed = 0x08,
        BodyEnableFailed = 0x09,
        BodyDisableFailed = 0x0A,
        CommandApplyFailed = 0x0B
    };

    enum class CleanupCodeID : uint8_t
    {
        RPCDeinitFailed = 0x01,
        PowerDeinitFailed = 0x02,
        LegDeinitFailed = 0x03,
        EarDeinitFailed = 0x04,
        IMUDeinitFailed = 0x05,
    };

    enum class LocomotionCodeID : uint8_t
    {
        MotionProviderFailed = 0x01,
        KinematicsFailed = 0x02,
        GaitPlannerFailed = 0x03,
    };

    enum class KinematicsCodeID : uint8_t
    {
        LegIKFailed = 0x01,
        TooFar = 0x02,
        TooFarAfterHipRoll = 0x03,
    };

    /** <API_REF>
     * @error 0x04010101 LegInitFailed
     * @desc A leg could not be initialized.
     * @fix This is likely a bug in the firmware or a failing hardware component. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg initialization status.
     */
    class ErrorEventLegInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegInitFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Initialization, InitializationCodeID::LegInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04010201 EarInitFailed
     * @desc An ear joint could not be initialized.
     * @fix This is likely a bug in the firmware or a failing hardware component. Check the below error for more information.
     * @payload side uint8_t The ear side (0 left, 1 right).
     * @payload status int32_t The ear initialization status.
     */
    class ErrorEventEarInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEarInitFailed(uint8_t side, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Initialization, InitializationCodeID::EarInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(side);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04010301 IMUInitFailed
     * @desc The IMU could not be initialized for the body.
     * @fix This can be a bug in the firmware, a wrong configuration (wrong I2C pins or wrong IMU type), or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The IMU initialization status.
     */
    class ErrorEventIMUInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventIMUInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Initialization, InitializationCodeID::IMUInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04010401 PowerInitFailed
     * @desc The power driver could not be initialized for the body.
     * @fix This is likely a bug in the firmware or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The power-driver initialization status.
     */
    class ErrorEventPowerInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventPowerInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Initialization, InitializationCodeID::PowerInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04010501 RPCInitFailed
     * @desc RPC layer could not be initialized for the body.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload status int32_t The RPC initialization status.
     */
    class ErrorEventRPCInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventRPCInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Initialization, InitializationCodeID::RPCInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020101 IMUEstimateStateFailed
     * @desc The body IMU state estimation failed.
     * @fix This is probably a bug in the firmware, a wrong configuration (wrong IMU type / I2C pins), or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The IMU state-estimation status.
     */
    class ErrorEventIMUEstimateStateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventIMUEstimateStateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::IMUEstimateStateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020201 LegEstimateStateFailed
     * @desc A leg state could not be estimated.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg state-estimation status.
     */
    class ErrorEventLegEstimateStateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegEstimateStateFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::LegEstimateStateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020301 LegCommandApplyFailed
     * @desc A command could not be applied to a leg.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The command-application status.
     */
    class ErrorEventLegCommandApplyFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegCommandApplyFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::LegCommandApplyFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020401 EarCommandApplyFailed
     * @desc A command could not be applied to an ear joint.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload side uint8_t The ear side (0 left, 1 right).
     * @payload status int32_t The command-application status.
     */
    class ErrorEventEarCommandApplyFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEarCommandApplyFailed(uint8_t side, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::EarCommandApplyFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(side);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020501 LegEnableFailed
     * @desc A leg could not be enabled.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg-enable status.
     */
    class ErrorEventLegEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegEnableFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::LegEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020601 EarEnableFailed
     * @desc An ear joint could not be enabled.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload side uint8_t The ear side (0 left, 1 right).
     * @payload status int32_t The enable status.
     */
    class ErrorEventEarEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEarEnableFailed(uint8_t side, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::EarEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(side);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020701 LegDisableFailed
     * @desc A leg could not be disabled.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg-disable status.
     */
    class ErrorEventLegDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegDisableFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::LegDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020801 EarDisableFailed
     * @desc An ear joint could not be disabled.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload side uint8_t The ear side (0 left, 1 right).
     * @payload status int32_t The disable status.
     */
    class ErrorEventEarDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEarDisableFailed(uint8_t side, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::EarDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(side);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020901 BodyEnableFailed
     * @desc The body could not be enabled by the control loop.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The body-enable status.
     */
    class ErrorEventBodyEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventBodyEnableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::BodyEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020A01 BodyDisableFailed
     * @desc The body could not be disabled by the control loop.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The body-disable status.
     */
    class ErrorEventBodyDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventBodyDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::BodyDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04020B01 CommandApplyFailed
     * @desc A command could not be applied to the body.
     * @fix This is likely a bug in the firmware, a wrong configuration (MotorDriver / AnalogReader), or a failing hardware component. Check the below error for more information.
     * @payload status int32_t The command-application status.
     */
    class ErrorEventCommandApplyFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventCommandApplyFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Runtime, RuntimeCodeID::CommandApplyFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04030101 RPCDeinitFailed
     * @desc RPC could not be deinitialized for the body.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload status int32_t The RPC deinitialization status.
     */
    class ErrorEventRPCDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventRPCDeinitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Cleanup, CleanupCodeID::RPCDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04030201 PowerDeinitFailed
     * @desc The power driver could not be deinitialized for the body.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload status int32_t The power-driver deinitialization status.
     */
    class ErrorEventPowerDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventPowerDeinitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Cleanup, CleanupCodeID::PowerDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04030301 LegDeinitFailed
     * @desc A leg could not be deinitialized.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg deinitialization status.
     */
    class ErrorEventLegDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegDeinitFailed(int32_t legId, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Cleanup, CleanupCodeID::LegDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04030401 EarDeinitFailed
     * @desc An ear joint could not be deinitialized.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload side uint8_t The ear side (0 left, 1 right).
     * @payload status int32_t The deinitialization status.
     */
    class ErrorEventEarDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEarDeinitFailed(uint8_t side, int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Cleanup, CleanupCodeID::EarDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(side);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04030501 IMUDeinitFailed
     * @desc The IMU could not be deinitialized for the body.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload status int32_t The IMU deinitialization status.
     */
    class ErrorEventIMUDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventIMUDeinitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Cleanup, CleanupCodeID::IMUDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04040101 MotionProviderFailed
     * @desc A body motion-provider operation failed.
     * @fix This is likely a bug in the firmware. Check the below error for more information.
     * @payload status int32_t The motion-provider operation status.
     */
    class ErrorEventMotionProviderFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventMotionProviderFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, LocomotionCodeID::MotionProviderFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04040201 KinematicsFailed
     * @desc The body inverse kinematics operation failed.
     * @fix This is likely a bug in the firmware, or an impossible position / configuration of the body. Check the below error for more information.
     * @payload status int32_t The kinematics operation status.
     */
    class ErrorEventKinematicsFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventKinematicsFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, LocomotionCodeID::KinematicsFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04040301 GaitPlannerFailed
     * @desc The gait planner operation failed.
     * @fix This is likely a bug in the firmware, or an impossible gait configuration / motion. Check the below error for more information.
     * @payload status int32_t The gait-planner operation status.
     */
    class ErrorEventGaitPlannerFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventGaitPlannerFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, LocomotionCodeID::GaitPlannerFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04050101 LegIKFailed
     * @desc The inverse kinematics operation for a leg failed.
     * @fix This is likely a bug in the firmware, or an impossible leg configuration / position. Check the below error for more information.
     * @payload legId int32_t The leg index that failed.
     * @payload status int32_t The leg inverse-kinematics operation status.
     */
    class ErrorEventLegIKFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLegIKFailed(int32_t status, int32_t legId) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, KinematicsCodeID::LegIKFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(legId);
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x04050201 TooFar
     * @desc The inverse kinematics operation for a leg failed because the target position is too far.
     * @fix This is likely a bug in the firmware, or an impossible leg configuration / position. Check the below error for more information.
     * @payload distance float The distance to the target position.
     */
    class ErrorEventKinematicsTooFar : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventKinematicsTooFar(float distance) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, KinematicsCodeID::TooFar, Error::ErrorSeverity::Trace)
        {
            appendPayload(distance);
        }
    };

    /** <API_REF>
     * @error 0x04050301 TooFarAfterHipRoll
     * @desc The inverse kinematics operation for a leg failed because the target position is too far after hip roll compensation.
     * @fix This is likely a bug in the firmware, or an impossible leg configuration / position. Check the below error for more information.
     * @payload distance float The distance to the target position after hip roll compensation.
     */
    class ErrorEventKinematicsTooFarAfterHipRoll : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventKinematicsTooFarAfterHipRoll(float distance) :
            ErrorEventBuilder(Error::ModuleID::Body, SubmoduleID::Locomotion, KinematicsCodeID::TooFarAfterHipRoll, Error::ErrorSeverity::Trace)
        {
            appendPayload(distance);
        }
    };

}
