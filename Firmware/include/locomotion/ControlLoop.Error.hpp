#pragma once

#include "common/Error.hpp"

namespace ControlLoopErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Startup = 0x02,
        Runtime = 0x03,
        Provider = 0x04,
        Cleanup = 0x05,
    };

    enum class InitializationCodeID : uint8_t
    {
        TimerCreateFailed = 0x01,
        TimerCallbackRegisterFailed = 0x02,
        TimerAlarmConfigureFailed = 0x03,
        TimerEnableFailed = 0x04,
        TaskCreateFailed = 0x05,
    };

    enum class StartupCodeID : uint8_t
    {
        TimerStartFailed = 0x01,
    };

    enum class RuntimeCodeID : uint8_t
    {
        JointLookupFailed = 0x02,
        BodyStateFailed = 0x03,
        ADCReadFailed = 0x04,
        MotorWriteFailed = 0x05,
        ADCChannelsReadFailed = 0x06,
        TimerStopFailed = 0x07,
    };

    enum class ProviderCodeID : uint8_t
    {
        MotionProviderFailed = 0x01,
        ProviderRestoreFailed = 0x02,
        ProviderSetFailed = 0x03,
        ProviderTickFailed = 0x04,
        PendingProviderFailed = 0x05,
        NoProvider = 0x06,
        ProviderTypeMismatch = 0x07,
    };

    enum class CleanupCodeID : uint8_t
    {
        TimerDisableFailed = 0x01,
        TimerDeleteFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x19010101 TimerCreateFailed
     * @desc The control-loop timer could not be created.
     * @fix This is likely a bug in the firmware or chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Initialization, InitializationCodeID::TimerCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19010201 TimerCallbackRegisterFailed
     * @desc The control-loop timer callback could not be registered.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerCallbackRegisterFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerCallbackRegisterFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Initialization, InitializationCodeID::TimerCallbackRegisterFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19010301 TimerAlarmConfigureFailed
     * @desc The control-loop timer alarm could not be configured.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerAlarmConfigureFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerAlarmConfigureFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Initialization, InitializationCodeID::TimerAlarmConfigureFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19010401 TimerEnableFailed
     * @desc The control-loop timer could not be enabled.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerEnableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Initialization, InitializationCodeID::TimerEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19010501 TaskCreateFailed
     * @desc The control-loop task could not be created.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTaskCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTaskCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Initialization, InitializationCodeID::TaskCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19020101 TimerStartFailed
     * @desc The control-loop timer could not be started.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Startup, StartupCodeID::TimerStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030201 JointLookupFailed
     * @desc A joint required by the control loop during enabling or disabling could not be found.
     * @fix This is likely a bug in the firmware or a wrong configuration. Check the code and config files and ensure that all required joints are properly defined and initialized.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJointLookupFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJointLookupFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::JointLookupFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030301 BodyStateFailed
     * @desc The control-loop body state could not be obtained.
     * @fix This is likely a bug in the firmware, a wrong configuration, or a hardware issue. Check the wiring and hardware connections, as well as modified config files.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventBodyStateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBodyStateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::BodyStateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030401 ADCReadFailed
     * @desc The control-loop ADC read failed.
     * @fix This is likely a bug in the firmware, a wrong configuration, or a hardware issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventADCReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventADCReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::ADCReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030501 MotorWriteFailed
     * @desc The control loop could not write a motor command.
     * @fix This is likely a bug in the firmware, a wrong configuration, or a hardware issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventMotorWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMotorWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::MotorWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030601 ADCChannelsReadFailed
     * @desc The control loop could not read all analog channels.
     * @fix This is likely a bug in the firmware, a wrong configuration, or a hardware issue. Check below error for more information.
     * @payload status int32 The status returned by the analog-channel read operation.
     */
    class ErrorEventADCChannelsReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventADCChannelsReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::ADCChannelsReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19040201 ProviderRestoreFailed
     * @desc The previous motion provider could not be restored.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that the motion provider is properly implemented. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventProviderRestoreFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventProviderRestoreFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::ProviderRestoreFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19040301 ProviderSetFailed
     * @desc The motion provider could not be set.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that the motion provider is properly implemented. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventProviderSetFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventProviderSetFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::ProviderSetFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19040401 ProviderTickFailed
     * @desc The motion provider tick failed. Check below error for more information.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that all motion providers are properly implemented. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventProviderTickFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventProviderTickFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::ProviderTickFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19040501 PendingProviderFailed
     * @desc The pending motion provider could not be applied.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that all motion providers are properly implemented. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPendingProviderFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPendingProviderFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::PendingProviderFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19040601 NoProvider
     * @desc A motion provider was requested, but no provider is currently active.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that motion providers management is properly implemented. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventNoProvider : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventNoProvider() :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::NoProvider, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x19040701 ProviderTypeMismatch
     * @desc A motion provider was requested, but the active provider is of a different type.
     * @fix This is probably a bug in the firmware. If you are a developer, check the code and ensure that motion providers management is properly implemented. If you are a user, please report this issue.
     * @payload requestedType uint8 The type of the requested motion provider.
     * @payload activeType uint8 The type of the currently active motion provider.
     */
    class ErrorEventProviderTypeMismatch : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventProviderTypeMismatch(uint8_t requestedType, uint8_t activeType) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Provider, ProviderCodeID::ProviderTypeMismatch, Error::ErrorSeverity::Trace)
        {
            appendPayload(requestedType);
            appendPayload(activeType);
        }
    };

    /** <API_REF>
     * @error 0x19050101 TimerDisableFailed
     * @desc The control-loop timer could not be disabled.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Cleanup, CleanupCodeID::TimerDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19050201 TimerDeleteFailed
     * @desc The control-loop timer could not be deleted.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTimerDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerDeleteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Cleanup, CleanupCodeID::TimerDeleteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x19030701 TimerStopFailed
     * @desc The control-loop timer could not be stopped during a runtime stop request.
     * @fix This is likely a bug in the firmware or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The timer-stop error code.
     */
    class ErrorEventTimerStopFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTimerStopFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::ControlLoop, SubmoduleID::Runtime, RuntimeCodeID::TimerStopFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}
