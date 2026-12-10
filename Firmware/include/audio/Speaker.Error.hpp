#pragma once
#include "common/Error.hpp"
#include "esp_err.h"

namespace SpeakerErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
        Cleanup = 0x03,
    };

    enum class InitializationCodeID : uint8_t
    {
        I2SChannelCreateFailed = 0x01,
        ModeInitFailed = 0x02,
        ChannelEnableFailed = 0x03,
        MixerTaskCreateFailed = 0x04,
    };

    enum class RuntimeCodeID : uint8_t
    {
        ProviderSlotUnavailable = 0x01,
        SoundFilesystemInitFailed = 0x02,
        SoundFileSizeFailed = 0x03,
        InvalidWavFile = 0x04,
        SoundBufferAllocationFailed = 0x05,
        SoundFileReadFailed = 0x06,
        DataChunkMissing = 0x07,
        ChannelNotInitialized = 0x08,
        SampleWriteFailed = 0x09,
    };

    enum class CleanupCodeID : uint8_t
    {
        ChannelDisableFailed = 0x01,
        ChannelDeleteFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x0E010101 I2SChannelCreateFailed
     * @desc The speaker I2S channel could not be created.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload err uint32 The ESP-IDF error code from channel creation.
     */
    class ErrorEventI2SChannelCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventI2SChannelCreateFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Initialization, InitializationCodeID::I2SChannelCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E010201 ModeInitFailed
     * @desc The configured speaker I2S mode could not be initialized.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload err uint32 The ESP-IDF error code from mode initialization.
     */
    class ErrorEventModeInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventModeInitFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Initialization, InitializationCodeID::ModeInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E010301 ChannelEnableFailed
     * @desc The speaker I2S channel could not be enabled.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong I2S pins or I2S mode). Check the below error for more information.
     * @payload err uint32 The ESP-IDF error code from channel enable.
     */
    class ErrorEventChannelEnableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventChannelEnableFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Initialization, InitializationCodeID::ChannelEnableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E010401 MixerTaskCreateFailed
     * @desc The SoundMixer background task could not be created.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload err int32 The FreeRTOS task-creation result.
     */
    class ErrorEventMixerTaskCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventMixerTaskCreateFailed(int32_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Initialization, InitializationCodeID::MixerTaskCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E030101 ChannelDisableFailed
     * @desc The speaker I2S channel could not be disabled during cleanup.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload err uint32 The ESP-IDF error code from channel disable.
     */
    class ErrorEventChannelDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventChannelDisableFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Cleanup, CleanupCodeID::ChannelDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E030201 ChannelDeleteFailed
     * @desc The speaker I2S channel could not be deleted during cleanup.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload err uint32 The ESP-IDF error code from channel deletion.
     */
    class ErrorEventChannelDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventChannelDeleteFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Cleanup, CleanupCodeID::ChannelDeleteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x0E020101 ProviderSlotUnavailable
     * @desc No SoundMixer provider slot was available for the requested audio source.
     * @fix This is likely a bug in the firmware. If you are using multiple audio sources, ensure that the number of sources does not exceed the maximum number of provider slots.
     */
    class ErrorEventProviderSlotUnavailable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventProviderSlotUnavailable() :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::ProviderSlotUnavailable, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x0E020201 SoundFilesystemInitFailed
     * @desc The filesystem could not be initialized before loading a sound file.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The filesystem initialization status.
     */
    class ErrorEventSoundFilesystemInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSoundFilesystemInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::SoundFilesystemInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0E020301 SoundFileSizeFailed
     * @desc The size of the requested sound file could not be read.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The file-size lookup status.
     */
    class ErrorEventSoundFileSizeFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSoundFileSizeFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::SoundFileSizeFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0E020401 InvalidWavFile
     * @desc The requested file is too small to contain a valid WAV header.
     * @fix Double check the sound file to ensure it is a valid WAV file and that it is not corrupted. If the file is valid, this is likely a bug in the firmware, or a corrupted filesystem.
     * @payload size int32 The size of the invalid file in bytes.
     */
    class ErrorEventInvalidWavFile : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventInvalidWavFile(int32_t size) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::InvalidWavFile, Error::ErrorSeverity::Trace)
        {
            appendPayload(size);
        }
    };

    /** <API_REF>
     * @error 0x0E020501 SoundBufferAllocationFailed
     * @desc Memory for the sound file buffer could not be allocated.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload size int32 The requested buffer size in bytes.
     */
    class ErrorEventSoundBufferAllocationFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSoundBufferAllocationFailed(int32_t size) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::SoundBufferAllocationFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(size);
        }
    };

    /** <API_REF>
     * @error 0x0E020601 SoundFileReadFailed
     * @desc The requested WAV sound file could not be read.
     * @fix This is likely a bug in the firmware, or a corrupted filesystem. Check the below error for more information.
     * @payload status int32 The file read status.
     */
    class ErrorEventSoundFileReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSoundFileReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::SoundFileReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x0E020701 DataChunkMissing
     * @desc The WAV file does not contain a data chunk; playback will use the fallback offset.
     * @fix Double check the sound file to ensure it is a valid WAV file and that it is not corrupted. If the file is valid, this is likely a bug in the firmware, or a corrupted filesystem.
     */
    class ErrorEventDataChunkMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventDataChunkMissing() :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::DataChunkMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x0E020801 ChannelNotInitialized
     * @desc Samples were submitted before the speaker I2S channel was initialized.
     * @fix This is likely a bug in the firmware. If you are a developer, check that the speaker channel is initialized before submitting samples. If you are a user, please report this issue.
     */
    class ErrorEventChannelNotInitialized : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventChannelNotInitialized() :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::ChannelNotInitialized, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x0E020901 SampleWriteFailed
     * @desc The speaker I2S channel could not write the submitted samples.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     * @payload status int32 The I2S write status.
     */
    class ErrorEventSampleWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSampleWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Speaker, SubmoduleID::Runtime, RuntimeCodeID::SampleWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}