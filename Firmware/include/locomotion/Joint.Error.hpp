#pragma once

#include "common/Error.hpp"

namespace JointErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
        Cleanup = 0x03,
    };

    enum class InitializationCodeID : uint8_t
    {
        CalibrationInitFailed = 0x01,
        MotorControllerInitFailed = 0x02,
    };

    enum class RuntimeCodeID : uint8_t
    {
        PositionReadFailed = 0x01,
        ControllerNotEnabled = 0x02,
        PositionWriteFailed = 0x03,
        ControllerEnableFailed = 0x04,
        JointUnavailable = 0x05,
        MotionProviderFailed = 0x06,
        JointStuck = 0x07,
    };

    enum class CleanupCodeID : uint8_t
    {
        MotorControllerDisableFailed = 0x01,
    };

    /** <API_REF>
     * @error 0x06010101 CalibrationInitFailed
     * @desc Joint calibration could not be initialized.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventCalibrationInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventCalibrationInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Initialization, InitializationCodeID::CalibrationInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06010201 MotorControllerInitFailed
     * @desc The joint motor controller could not be initialized.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventMotorControllerInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMotorControllerInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Initialization, InitializationCodeID::MotorControllerInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020101 PositionReadFailed
     * @desc The joint position could not be read.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPositionReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPositionReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::PositionReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020201 ControllerNotEnabled
     * @desc A joint operation was requested while its controller was disabled.
     * @fix This is probably a firmware bug. If you are a developer, check the joint state before calling this operation. If not, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventControllerNotEnabled : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventControllerNotEnabled(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::ControllerNotEnabled, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020301 PositionWriteFailed
     * @desc The joint position command could not be written.
     * @fix This is probably a firmware bug, or a hardware issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPositionWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPositionWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::PositionWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020401 ControllerEnableFailed
     * @desc The joint motor controller could not be enabled.
     * @fix This is probably a firmware bug, or a hardware issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventControllerEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventControllerEnableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::ControllerEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020501 JointUnavailable
     * @desc The requested joint is unavailable.
     * @fix This is probably a firmware bug, or a wrong configuration. Please check the robot configuration if you modified it, or report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointUnavailable : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointUnavailable(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::JointUnavailable, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06030101 MotorControllerDisableFailed
     * @desc The joint motor controller could not be disabled.
     * @fix This is probably a firmware bug, or a hardware issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventMotorControllerDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMotorControllerDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Cleanup, CleanupCodeID::MotorControllerDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020601 MotionProviderFailed
     * @desc The motion provider failed to provide a valid command for the joint.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventMotionProviderFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMotionProviderFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::MotionProviderFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x06020703 JointStuck
     * @desc One of the robot's joints is stuck (not moving to the required position).
     * @fix Check that the robot isn't self-colliding and that the motor is correctly wired.
     * @payload jointId uint8 The joint's Id, see Joint::Id enum.
     */
    class ErrorEventJointStuck : public Error::ErrorEventBuilder
    {
        public:
        explicit ErrorEventJointStuck(Joint::Id joint_id) :
            ErrorEventBuilder(Error::ModuleID::Joint, SubmoduleID::Runtime, RuntimeCodeID::JointStuck, Error::ErrorSeverity::Error)
        {
            appendPayload(static_cast<uint8_t>(joint_id));
        }
    };
}
