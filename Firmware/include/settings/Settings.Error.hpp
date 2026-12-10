#pragma once

#include "common/Error.hpp"

namespace SettingsErrors
{
    enum class SubmoduleID : uint8_t
    {
        Storage = 0x01,
        VersionDetection = 0x02,
        I2C = 0x03,
        Configuration = 0x04,
        FileOpen = 0x05,
    };

    enum class StorageCodeID : uint8_t
    {
        NVSOpenFailed = 0x01,
    };

    enum class VersionDetectionCodeID : uint8_t
    {
        InvalidVersion = 0x01,
        VersionReadFailed = 0x02,
        VersionWriteFailed = 0x03,
        VersionDetectFailed = 0x04,
        VersionUnknown = 0x05,
    };

    enum class I2CCodeID : uint8_t
    {
        InitFailed = 0x01,
        DeinitFailed = 0x02,
    };

    enum class ConfigurationCodeID : uint8_t
    {
        StreamDeserializeFailed = 0x01,
        StringDeserializeFailed = 0x02,
    };

    enum class FileOpenCodeID : uint8_t
    {
        OpenReadFailed = 0x01,
        OpenWriteFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x1B010101 NVSOpenFailed
     * @desc The settings NVS namespace could not be opened.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The NVS operation status.
     */
    class ErrorEventNVSOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSOpenFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::Storage, StorageCodeID::NVSOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B020101 InvalidVersion
     * @desc The stored robot version is not supported.
     * @fix This is probably a firmware bug. Check for firmware updates or erase your robot's NVS storage to reset the stored version.
     * @payload version int32 The unsupported stored version value.
     */
    class ErrorEventInvalidVersion : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventInvalidVersion(int32_t version) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::VersionDetection, VersionDetectionCodeID::InvalidVersion, Error::ErrorSeverity::Trace)
        {
            appendPayload(version);
        }
    };

    /** <API_REF>
     * @error 0x1B020201 VersionReadFailed
     * @desc The stored robot version could not be read.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The NVS read status.
     */
    class ErrorEventVersionReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventVersionReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::VersionDetection, VersionDetectionCodeID::VersionReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B020301 VersionWriteFailed
     * @desc The detected robot version could not be stored.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The NVS write status.
     */
    class ErrorEventVersionWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventVersionWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::VersionDetection, VersionDetectionCodeID::VersionWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B020401 VersionDetectFailed
     * @desc The robot hardware version could not be detected.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The version-detection status.
     */
    class ErrorEventVersionDetectFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventVersionDetectFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::VersionDetection, VersionDetectionCodeID::VersionDetectFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B020501 VersionUnknown
     * @desc The firmware could not determine the robot hardware version.
     * @fix This is probably a firmware bug, or a wrong configuration. Check below error for more information.
     * @payload version int32 The detected version value.
     */
    class ErrorEventVersionUnknown : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventVersionUnknown(int32_t version) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::VersionDetection, VersionDetectionCodeID::VersionUnknown, Error::ErrorSeverity::Trace)
        {
            appendPayload(version);
        }
    };

    /** <API_REF>
     * @error 0x1B030101 InitFailed
     * @desc The I2C bus could not be initialized for version detection.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The I2C initialization status.
     */
    class ErrorEventI2CInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventI2CInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::I2C, I2CCodeID::InitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B030201 DeinitFailed
     * @desc The I2C bus could not be deinitialized after version detection.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The I2C deinitialization status.
     */
    class ErrorEventI2CDeinitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventI2CDeinitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::I2C, I2CCodeID::DeinitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1B040101 StreamDeserializeFailed
     * @desc The settings configuration stream could not be deserialized.
     * @fix This is probably a firmware bug, a corrupted configuration, or a chip-specific issue. Check below error for more information.
     */
    class ErrorEventStreamDeserializeFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventStreamDeserializeFailed() :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::Configuration, ConfigurationCodeID::StreamDeserializeFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1B040201 StringDeserializeFailed
     * @desc The settings configuration string could not be deserialized.
     * @fix This is probably a firmware bug, a corrupted configuration, or a chip-specific issue. Check below error for more information.
     */
    class ErrorEventStringDeserializeFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventStringDeserializeFailed() :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::Configuration, ConfigurationCodeID::StringDeserializeFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1B050101 OpenReadFailed
     * @desc The settings file could not be opened for reading.
     * @fix This is probably a firmware bug, or an issue with the userdata filesystem. Check below error for more information.
     */
    class ErrorEventSettingsFileOpenReadFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventSettingsFileOpenReadFailed() :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::FileOpen, FileOpenCodeID::OpenReadFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1B050201 OpenWriteFailed
     * @desc The settings file could not be opened for writing.
     * @fix This is probably a firmware bug, or an issue with the userdata filesystem. Check below error for more information.
     */
    class ErrorEventSettingsFileOpenWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventSettingsFileOpenWriteFailed() :
            ErrorEventBuilder(Error::ModuleID::Settings, SubmoduleID::FileOpen, FileOpenCodeID::OpenWriteFailed, Error::ErrorSeverity::Trace)
        {
        }
    };
}
