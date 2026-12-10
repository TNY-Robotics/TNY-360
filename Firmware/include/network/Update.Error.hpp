#pragma once

#include "common/Error.hpp"

namespace UpdateErrors
{
    enum class SubmoduleID : uint8_t
    {
        State = 0x01,
        Task = 0x02,
        Metadata = 0x03,
        Firmware = 0x04,
        FirmwareValidation = 0x05,
        Filesystem = 0x06,
    };

    enum class StateCodeID : uint8_t
    {
        OtaStateReadFailed = 0x01,
        UpdateNotPending = 0x02,
    };

    enum class TaskCodeID : uint8_t
    {
        TaskCreateFailed = 0x01,
        FirmwareUpdateAborted = 0x02,
        FilesystemUpdateAborted = 0x03,
    };

    enum class MetadataCodeID : uint8_t
    {
        ApiConnectFailed = 0x01,
        ApiReadFailed = 0x02,
        JsonParseFailed = 0x03,
        ApiFieldsMissing = 0x04,
        FirmwareDownloadUrlMissing = 0x05,
        FilesystemDownloadUrlMissing = 0x06,
    };

    enum class FirmwareCodeID : uint8_t
    {
        OtaBeginFailed = 0x01,
        IncompleteDataReceived = 0x02,
        OtaFinishFailed = 0x03,
    };

    enum class FirmwareValidationCodeID : uint8_t
    {
        FirmwareVerifyFailed = 0x01,
        MarkValidFailed = 0x02,
        ImageValidationFailed = 0x03,
    };

    enum class FilesystemCodeID : uint8_t
    {
        StoragePartitionMissing = 0x01,
        HttpClientInitFailed = 0x02,
        HttpOpenFailed = 0x03,
        ContentLengthInvalid = 0x04,
        PartitionCapacityExceeded = 0x05,
        PartitionEraseFailed = 0x06,
        HttpReadFailed = 0x07,
        PrematureConnectionClose = 0x08,
        PartitionWriteFailed = 0x09,
        FilesystemIncomplete = 0x0A,
    };

    /** <API_REF>
     * @error 0x1C010101 OtaStateReadFailed
     * @desc The running OTA partition state could not be read.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventOtaStateReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventOtaStateReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::State, StateCodeID::OtaStateReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C010201 UpdateNotPending
     * @desc continueUpdate() was called, but no update is pending.
     * @fix This is probably a firmware bug. If you are a developer, check below errors for more details. If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventUpdateNotPending : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventUpdateNotPending(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::State, StateCodeID::UpdateNotPending, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C020101 TaskCreateFailed
     * @desc The asynchronous update task could not be created.
     * @fix This is probably a firmware bug. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventTaskCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTaskCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Task, TaskCodeID::TaskCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C020201 FirmwareUpdateAborted
     * @desc The firmware update process failed.
     * @fix This is probably a network problem or a firmware bug. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFirmwareUpdateAborted : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFirmwareUpdateAborted(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Task, TaskCodeID::FirmwareUpdateAborted, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C020301 FilesystemUpdateAborted
     * @desc The filesystem update process failed.
     * @fix This is probably a network problem or a firmware bug. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFilesystemUpdateAborted : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFilesystemUpdateAborted(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Task, TaskCodeID::FilesystemUpdateAborted, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030101 ApiConnectFailed
     * @desc The update API connection could not be opened.
     * @fix This is probably a network problem or a firmware bug. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventApiConnectFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventApiConnectFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::ApiConnectFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030201 ApiReadFailed
     * @desc The update API response could not be read.
     * @fix This is probably a network problem or a firmware bug. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventApiReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventApiReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::ApiReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030301 JsonParseFailed
     * @desc The update API response is not valid JSON.
     * @fix This is either a firmware bug, or a problem with the update API / Servers. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventJsonParseFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventJsonParseFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::JsonParseFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030401 ApiFieldsMissing
     * @desc The update API response is missing required fields.
     * @fix This is probably a firmware bug, or a problem with the update API / Servers. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventApiFieldsMissing : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventApiFieldsMissing(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::ApiFieldsMissing, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030501 FirmwareDownloadUrlMissing
     * @desc downloadFirmware() was called, but the firmware download URL is empty.
     * @fix This is probably a firmware bug. If you are a developer, make sure to call check_update() before calling download_firmware(). If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFirmwareDownloadUrlMissing : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFirmwareDownloadUrlMissing(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::FirmwareDownloadUrlMissing, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C030601 FilesystemDownloadUrlMissing
     * @desc downloadFilesystem() was called, but the filesystem download URL is empty.
     * @fix This is probably a firmware bug. If you are a developer, make sure to call check_update() before calling download_filesystem(). If you are a user, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFilesystemDownloadUrlMissing : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFilesystemDownloadUrlMissing(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Metadata, MetadataCodeID::FilesystemDownloadUrlMissing, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C040101 OtaBeginFailed
     * @desc The firmware OTA session could not be started.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventOtaBeginFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventOtaBeginFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Firmware, FirmwareCodeID::OtaBeginFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C040201 IncompleteDataReceived
     * @desc The firmware OTA session did not receive complete data.
     * @fix This is either a network problem, a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventIncompleteDataReceived : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventIncompleteDataReceived(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Firmware, FirmwareCodeID::IncompleteDataReceived, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C040301 OtaFinishFailed
     * @desc The firmware OTA session could not be finalized.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventOtaFinishFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventOtaFinishFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Firmware, FirmwareCodeID::OtaFinishFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C050101 FirmwareVerifyFailed
     * @desc The updated firmware failed verification.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFirmwareVerifyFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFirmwareVerifyFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::FirmwareValidation, FirmwareValidationCodeID::FirmwareVerifyFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C050201 MarkValidFailed
     * @desc The updated firmware could not be marked valid.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventMarkValidFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMarkValidFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::FirmwareValidation, FirmwareValidationCodeID::MarkValidFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C050301 ImageValidationFailed
     * @desc The downloaded firmware image failed validation.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventImageValidationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventImageValidationFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::FirmwareValidation, FirmwareValidationCodeID::ImageValidationFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060101 StoragePartitionMissing
     * @desc The storage partition could not be found.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStoragePartitionMissing : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStoragePartitionMissing(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::StoragePartitionMissing, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060201 HttpClientInitFailed
     * @desc The filesystem update HTTP client could not be initialized.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventHttpClientInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventHttpClientInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::HttpClientInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060301 HttpOpenFailed
     * @desc The filesystem update HTTP connection could not be opened.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventHttpOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventHttpOpenFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::HttpOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060401 ContentLengthInvalid
     * @desc The filesystem update response has an invalid content length.
     * @fix This is probably a firmware bug, a network problem, or an issue with the update server. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventContentLengthInvalid : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventContentLengthInvalid(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::ContentLengthInvalid, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060501 PartitionCapacityExceeded
     * @desc The filesystem image exceeds the storage partition capacity.
     * @fix The new update requires a new partition layout. Please update the firmware using an external tool (e.g. Web Flasher).
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPartitionCapacityExceeded : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPartitionCapacityExceeded(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::PartitionCapacityExceeded, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060601 PartitionEraseFailed
     * @desc The storage partition could not be erased.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPartitionEraseFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPartitionEraseFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::PartitionEraseFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060701 HttpReadFailed
     * @desc The filesystem update stream could not be read.
     * @fix This is probably a network problem or an issue with the update server. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventHttpReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventHttpReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::HttpReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060801 PrematureConnectionClose
     * @desc The server closed the filesystem download before all data arrived.
     * @fix This is probably a network problem or an issue with the update server. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPrematureConnectionClose : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPrematureConnectionClose(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::PrematureConnectionClose, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060901 PartitionWriteFailed
     * @desc Filesystem data could not be written to the storage partition.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPartitionWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPartitionWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::PartitionWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1C060A01 FilesystemIncomplete
     * @desc The downloaded filesystem image is incomplete.
     * @fix The new update requires a new partition layout. Please update the firmware using an external tool (e.g. Web Flasher).
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFilesystemIncomplete : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFilesystemIncomplete(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Update, SubmoduleID::Filesystem, FilesystemCodeID::FilesystemIncomplete, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

}
