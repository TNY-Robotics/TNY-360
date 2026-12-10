#pragma once

#include "common/Error.hpp"

namespace MicrophoneErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
        Cleanup = 0x03,
    };

    enum class InitializationCodeID : uint8_t
    {
        I2SCreateFailed = 0x01,
        ModeInitFailed = 0x02,
        ChannelEnableFailed = 0x03,
    };

    enum class RuntimeCodeID : uint8_t
    {
        NotInitialized = 0x01,
        ReadFailed = 0x02,
        EmptyRead = 0x03,
    };

    enum class CleanupCodeID : uint8_t
    {
        ChannelDisableFailed = 0x01,
        ChannelDeleteFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x0F010101 I2SCreateFailed
     * @desc The microphone I2S channel could not be created.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload status int32 The I2S channel creation error code.
     */
    class ErrorEventI2SCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventI2SCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Initialization, InitializationCodeID::I2SCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0F010202 ModeInitFailed
     * @desc The microphone I2S standard-mode or PDM-mode initialization failed.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload status int32 The I2S standard-mode or PDM-mode initialization error code.
     */
    class ErrorEventModeInitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventModeInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Initialization, InitializationCodeID::ModeInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0F010301 ChannelEnableFailed
     * @desc The microphone I2S channel could not be enabled.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload status int32 The I2S channel-enable error code.
     */
    class ErrorEventChannelEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventChannelEnableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Initialization, InitializationCodeID::ChannelEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0F020101 NotInitialized
     * @desc A microphone read was requested before the channel was initialized.
     * @fix This is likely a bug in the firmware. If you are a developer, check that the microphone is initialized before reading samples. If you are a user, please report this issue.
     */
    class ErrorEventNotInitialized : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventNotInitialized() :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Runtime, RuntimeCodeID::NotInitialized, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x0F020201 ReadFailed
     * @desc The microphone read operation failed.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload status int32 The I2S read error code.
     */
    class ErrorEventReadFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Runtime, RuntimeCodeID::ReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0F020301 EmptyRead
     * @desc The microphone read completed without returning any samples.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     */
    class ErrorEventEmptyRead : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEmptyRead() :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Runtime, RuntimeCodeID::EmptyRead, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x0F030101 ChannelDisableFailed
     * @desc The microphone I2S channel could not be disabled.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The I2S channel-disable error code.
     */
    class ErrorEventChannelDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventChannelDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Cleanup, CleanupCodeID::ChannelDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0F030201 ChannelDeleteFailed
     * @desc The microphone I2S channel could not be deleted.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The I2S channel-delete error code.
     */
    class ErrorEventChannelDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventChannelDeleteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Microphone, SubmoduleID::Cleanup, CleanupCodeID::ChannelDeleteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}
