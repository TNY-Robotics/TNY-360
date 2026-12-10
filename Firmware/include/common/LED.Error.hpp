#pragma once
#include "common/LED.hpp"
#include "common/Error.hpp"
#include "esp_err.h"

namespace LED
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
    };

    enum class CodeID : uint8_t
    {
        // Initialization
        TXChannel = 0x01,
        Encoder = 0x02,
        Enable = 0x03,
        TaskInit = 0x04,
    };

    /** <API_REF>
     * @error 0x14010101 TXChannel
     * @desc Failed to initialize the LED TX channel (RMT).
     * @fix Check if the RMT peripheral is already in use or if the memory is exhausted.
     * @payload err uint32 The underlying ESP-IDF error code.
     */
    class ErrorEventTXChannelInit : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventTXChannelInit(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::LED, SubmoduleID::Initialization, CodeID::TXChannel, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x14010201 Encoder
     * @desc Failed to initialize the WS2812 bytes encoder.
     * @fix Check the WS2812 timing configuration parameters.
     * @payload err uint32 The underlying ESP-IDF error code.
     */
    class ErrorEventEncoderInit : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEncoderInit(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::LED, SubmoduleID::Initialization, CodeID::Encoder, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x14010301 Enable
     * @desc Failed to enable the LED TX channel (RMT).
     * @fix Check if the RMT peripheral is already in use or if the memory is exhausted.
     * @payload err uint32 The underlying ESP-IDF error code.
     */
    class ErrorEventEnable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEnable(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::LED, SubmoduleID::Initialization, CodeID::Enable, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    /** <API_REF>
     * @error 0x14010401 TaskInit
     * @desc Failed to create the LED update task.
     * @fix Check if the FreeRTOS task creation failed due to insufficient memory or priority issues.
     * @payload err uint32 The underlying FreeRTOS error code.
     */
    class ErrorEventTaskInit : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventTaskInit(BaseType_t err) :
            ErrorEventBuilder(Error::ModuleID::LED, SubmoduleID::Initialization, CodeID::TaskInit, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };

    enum class RuntimeCodeID : uint8_t
    {
        TransmitFailed = 0x01,
    };

    /** <API_REF>
     * @error 0x14020101 TransmitFailed
     * @desc The RMT transmission of the LED strip data failed.
     * @fix This is likely a bug in the firmware, a chip-specific issue, or a wrong configuration (wrong RMT pins or RMT mode in LED configuration). Check the below error for more information.
     * @payload err uint32 The error returned by the RMT transmission operation.
     */
    class ErrorEventTransmitFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventTransmitFailed(esp_err_t err) :
            ErrorEventBuilder(Error::ModuleID::LED, SubmoduleID::Runtime, RuntimeCodeID::TransmitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(err);
        }
    };
}