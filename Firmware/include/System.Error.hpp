#pragma once

#include "common/Error.hpp"
#include "esp_err.h"

namespace System
{
    enum class SubmoduleID : uint8_t
    {
        Boot = 0x01,
        Initialization = 0x02,
        Startup = 0x03,
        BootState = 0x04,
    };

    enum class BootCodeID : uint8_t
    {
        InitFailed = 0x01,
        StartFailed = 0x02,
    };

    enum class InitializationCodeID : uint8_t
    {
        NVSInitFailed = 0x01,
        SettingsInitFailed = 0x02,
        DiagnosticInitFailed = 0x03,
        NetworkInitFailed = 0x04,
        LEDInitFailed = 0x05,
        UIInitFailed = 0x06,
    };

    enum class StartupCodeID : uint8_t
    {
        NetworkStartFailed = 0x01,
    };

    enum class BootStateCodeID : uint8_t
    {
        NamespaceOpenFailed = 0x01,
        FlagReadFailed = 0x02,
        FlagWriteFailed = 0x03,
    };

    /** <API_REF>
     * @error 0x01010104 InitFailed
     * @desc Failed to initialize the robot.
     * @fix Check the other errors for more information.
     */
    class ErrorEventInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventInitFailed() :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Boot, BootCodeID::InitFailed, Error::ErrorSeverity::Critical)
        {
        }
    };

    /** <API_REF>
     * @error 0x01010204 StartFailed
     * @desc Failed to start the robot.
     * @fix Check the other errors for more information.
     */
    class ErrorEventStartFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventStartFailed() :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Boot, BootCodeID::StartFailed, Error::ErrorSeverity::Critical)
        {
        }
    };

    /** <API_REF>
     * @error 0x01020201 SettingsInitFailed
     * @desc Settings initialization failed during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The initialization error code.
     */
    class ErrorEventSettingsInitializationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSettingsInitializationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Initialization, InitializationCodeID::SettingsInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01020302 DiagnosticInitFailed
     * @desc Diagnostic initialization failed during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The initialization error code.
     */
    class ErrorEventDiagnosticInitializationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDiagnosticInitializationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Initialization, InitializationCodeID::DiagnosticInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01020402 NetworkInitFailed
     * @desc Network initialization failed during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The initialization error code.
     */
    class ErrorEventNetworkInitializationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNetworkInitializationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Initialization, InitializationCodeID::NetworkInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01020502 LEDInitFailed
     * @desc LED initialization failed during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The initialization error code.
     */
    class ErrorEventLEDInitializationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventLEDInitializationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Initialization, InitializationCodeID::LEDInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01020602 UIInitFailed
     * @desc UI initialization failed during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The initialization error code.
     */
    class ErrorEventUIInitializationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventUIInitializationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Initialization, InitializationCodeID::UIInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01030102 NetworkStartFailed
     * @desc The network manager failed to start during system startup.
     * @fix Check the below error for more information.
     * @payload status int32 The startup error code.
     */
    class ErrorEventNetworkStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNetworkStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::Startup, StartupCodeID::NetworkStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01040101 NamespaceOpenFailed
     * @desc The boot-state NVS namespace could not be opened.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The NVS operation status.
     */
    class ErrorEventBootNamespaceOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootNamespaceOpenFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::BootState, BootStateCodeID::NamespaceOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01040201 FlagReadFailed
     * @desc The boot-state flag could not be read.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The NVS read status.
     */
    class ErrorEventBootFlagReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootFlagReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::BootState, BootStateCodeID::FlagReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x01040301 FlagWriteFailed
     * @desc The boot-state flag could not be written to the NVS partition.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The NVS write status.
     */
    class ErrorEventBootFlagWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventBootFlagWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::System, SubmoduleID::BootState, BootStateCodeID::FlagWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}