#pragma once

#include "common/Error.hpp"

namespace StorageErrors
{
    enum class SubmoduleID : uint8_t
    {
        Filesystem = 0x01,
        NVS = 0x02,
        File = 0x03,
        Directory = 0x04,
    };

    enum class FilesystemCodeID : uint8_t
    {
        FilesystemMountFailed = 0x01,
        UserdataMountFailed = 0x02,
        FilesystemUnmountFailed = 0x03,
        UserdataUnmountFailed = 0x04,
    };

    enum class NVSCodeID : uint8_t
    {
        InitEraseFailed = 0x01,
        InitFailed = 0x02,
        NamespaceMissing = 0x03,
        NamespaceOpenFailed = 0x04,
        Erased = 0x05,
    };

    enum class FileCodeID : uint8_t
    {
        SizeReadFailed = 0x01,
        OpenReadFailed = 0x02,
        ReadFailed = 0x03,
        OpenWriteFailed = 0x04,
        WriteFailed = 0x05,
        DeleteFailed = 0x06,
    };

    enum class DirectoryCodeID : uint8_t
    {
        DeleteFailed = 0x01,
    };

    /** <API_REF>
     * @error 0x17010101 FilesystemMountFailed
     * @desc The LittleFS filesystem could not be mounted.
     * @fix This is a chip-specific issue. Try erasing and flashing the chip again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The filesystem mount error code.
     */
    class ErrorEventFilesystemMountFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFilesystemMountFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::Filesystem, FilesystemCodeID::FilesystemMountFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17010201 UserdataMountFailed
     * @desc The userdata filesystem could not be mounted.
     * @fix This is a chip-specific issue. Try erasing and flashing the chip again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The filesystem mount error code.
     */
    class ErrorEventUserdataMountFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventUserdataMountFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::Filesystem, FilesystemCodeID::UserdataMountFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17010301 FilesystemUnmountFailed
     * @desc The LittleFS filesystem could not be unmounted.
     * @fix This is a chip-specific issue. Try restarting the robot. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The filesystem unmount error code.
     */
    class ErrorEventFilesystemUnmountFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFilesystemUnmountFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::Filesystem, FilesystemCodeID::FilesystemUnmountFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17010401 UserdataUnmountFailed
     * @desc The userdata filesystem could not be unmounted.
     * @fix This is a chip-specific issue. Try restarting the robot. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The filesystem unmount error code.
     */
    class ErrorEventUserdataUnmountFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventUserdataUnmountFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::Filesystem, FilesystemCodeID::UserdataUnmountFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17020502 Erased
     * @desc The NVS flash has been erased after an initialization failure.
     * @fix This is a chip-specific issue. It might be damaged or corrupted. Try erasing and flashing the chip again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventNVSErased : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventNVSErased() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::NVS, NVSCodeID::Erased, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17020101 InitEraseFailed
     * @desc Erasing NVS after an initialization failure did not succeed.
     * @fix This is a chip-specific issue. Try erasing and flashing the chip again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The NVS erase error code.
     */
    class ErrorEventNVSInitEraseFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSInitEraseFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::NVS, NVSCodeID::InitEraseFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17020201 InitFailed
     * @desc NVS initialization failed.
     * @fix This is a chip-specific issue. Try erasing the flash memory and restarting the robot. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The NVS initialization error code.
     */
    class ErrorEventNVSInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::NVS, NVSCodeID::InitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17020301 NamespaceMissing
     * @desc The requested NVS namespace does not exist. Some part of the system is trying to access a non-existent NVS namespace.
     * @fix If you are a developer, check the code that is trying to access the NVS namespace. If you are a user, this is likely a bug in the firmware. Please report it to the developers.
     * @payload status int32 The NVS namespace lookup result.
     */
    class ErrorEventNVSNamespaceMissing : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSNamespaceMissing(int32_t status, const char* namespace_name) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::NVS, NVSCodeID::NamespaceMissing, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17020401 NamespaceOpenFailed
     * @desc The requested NVS namespace could not be opened.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Try erasing the flash and restarting the robot. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The NVS namespace open error code.
     */
    class ErrorEventNVSNamespaceOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSNamespaceOpenFailed(int32_t status, const char* namespace_name) :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::NVS, NVSCodeID::NamespaceOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x17030101 SizeReadFailed
     * @desc The size of the requested file could not be read.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileSizeReadFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileSizeReadFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::SizeReadFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17030201 OpenReadFailed
     * @desc The file could not be opened for reading.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileOpenReadFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileOpenReadFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::OpenReadFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17030301 ReadFailed
     * @desc The requested file data could not be read.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileReadFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileReadFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::ReadFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17030401 OpenWriteFailed
     * @desc The file could not be opened for writing.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileOpenWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileOpenWriteFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::OpenWriteFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17030501 WriteFailed
     * @desc The requested file data could not be written.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileWriteFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::WriteFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17030601 DeleteFailed
     * @desc The requested file could not be deleted.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventFileDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventFileDeleteFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::File, FileCodeID::DeleteFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x17040101 DeleteFailed
     * @desc The requested directory could not be deleted.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     */
    class ErrorEventDirectoryDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventDirectoryDeleteFailed() :
            ErrorEventBuilder(Error::ModuleID::Storage, SubmoduleID::Directory, DirectoryCodeID::DeleteFailed, Error::ErrorSeverity::Trace)
        {
        }
    };
}
