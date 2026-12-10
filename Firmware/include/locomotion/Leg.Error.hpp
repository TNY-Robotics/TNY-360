#pragma once

#include "common/Error.hpp"

namespace LegErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
        Cleanup = 0x03,
    };

    enum class InitializationCodeID : uint8_t
    {
        JointInitFailed = 0x01,
    };

    enum class RuntimeCodeID : uint8_t
    {
        StateEstimateFailed = 0x01,
        CommandApplyFailed = 0x02,
        JointEnableFailed = 0x03,
    };

    enum class CleanupCodeID : uint8_t
    {
        JointDeinitFailed = 0x01,
        JointDisableFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x05010101 JointInitFailed
     * @desc A leg joint could not be initialized.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Initialization, InitializationCodeID::JointInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x05020101 StateEstimateFailed
     * @desc The leg state estimation failed.
     * @fix This is probably a firmware bug, a hardware issue, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStateEstimateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStateEstimateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Runtime, RuntimeCodeID::StateEstimateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x05020201 CommandApplyFailed
     * @desc A leg command could not be applied.
     * @fix This is probably a firmware bug, a hardware issue, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventCommandApplyFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventCommandApplyFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Runtime, RuntimeCodeID::CommandApplyFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x05020301 JointEnableFailed
     * @desc A leg joint could not be enabled.
     * @fix This is probably a firmware bug, a hardware issue, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointEnableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Runtime, RuntimeCodeID::JointEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x05030101 JointDeinitFailed
     * @desc A leg joint could not be deinitialized.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointDeinitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Cleanup, CleanupCodeID::JointDeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x05030201 JointDisableFailed
     * @desc A leg joint could not be disabled.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Leg, SubmoduleID::Cleanup, CleanupCodeID::JointDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

}
