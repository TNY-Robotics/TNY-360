#pragma once

#include "common/Error.hpp"

namespace DiagnosticErrors
{
    enum class SubmoduleID : uint8_t
    {
        BootState = 0x01,
        Components = 0x02,
    };

    enum class BootStateCodeID : uint8_t
    {
        NamespaceOpenFailed = 0x01,
        FlagReadFailed = 0x02,
        FlagWriteFailed = 0x03,
    };

    enum class ComponentsCodeID : uint8_t
    {
        SpeakerFactoryUnavailable = 0x01,
        MicrophoneFactoryUnavailable = 0x02,
        IMUCreateFailed = 0x03,
    };

    /** <API_REF>
     * @error 0x16010101 NamespaceOpenFailed
     * @desc The diagnostic boot-state NVS namespace could not be opened.
     * @fix This is probably a bug in the firmware, or a corrupted NVS partition. Check below error for more information.
     * @payload status int32 The NVS namespace open status.
     */
    class ErrorEventBootNamespaceOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootNamespaceOpenFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::BootState, BootStateCodeID::NamespaceOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x16010201 FlagReadFailed
     * @desc The diagnostic boot-state flag could not be read.
     * @fix This is probably a bug in the firmware, or a corrupted NVS partition. Check below error for more information.
     * @payload status int32 The NVS read status.
     */
    class ErrorEventBootFlagReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootFlagReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::BootState, BootStateCodeID::FlagReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x16010301 FlagWriteFailed
     * @desc The diagnostic boot-state flag could not be written.
     * @fix This is probably a bug in the firmware, or a corrupted NVS partition. Check below error for more information.
     * @payload status int32 The NVS write status.
     */
    class ErrorEventBootFlagWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootFlagWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::BootState, BootStateCodeID::FlagWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x16020102 SpeakerFactoryUnavailable
     * @desc The speaker factory is unavailable to diagnostics, it returned null.
     * @fix This is probably a bug in the firmware, or a wrong robot configuration. Check below error for more information.
     */
    class ErrorEventSpeakerFactoryUnavailable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventSpeakerFactoryUnavailable() :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::Components, ComponentsCodeID::SpeakerFactoryUnavailable, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x16020202 MicrophoneFactoryUnavailable
     * @desc The microphone factory is unavailable to diagnostics, it returned null.
     * @fix This is probably a bug in the firmware, or a wrong robot configuration. Check below error for more information.
     */
    class ErrorEventMicrophoneFactoryUnavailable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventMicrophoneFactoryUnavailable() :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::Components, ComponentsCodeID::MicrophoneFactoryUnavailable, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x16020302 IMUCreateFailed
     * @desc The IMU could not be created for diagnostics, it returned null.
     * @fix This is probably a bug in the firmware, or a wrong robot configuration. Check below error for more information.
     */
    class ErrorEventIMUCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventIMUCreateFailed() :
            ErrorEventBuilder(Error::ModuleID::Diagnostic, SubmoduleID::Components, ComponentsCodeID::IMUCreateFailed, Error::ErrorSeverity::Trace)
        {
        }
    };
}
