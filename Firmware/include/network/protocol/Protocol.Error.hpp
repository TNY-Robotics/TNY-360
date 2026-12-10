#pragma once

#include "common/Error.hpp"

namespace ProtocolErrors
{
    enum class SubmoduleID : uint8_t
    {
        PacketValidation = 0x01,
        Dispatch = 0x02,
        BodyControl = 0x03,
        WiFiCallback = 0x04,
    };

    enum class PacketValidationCodeID : uint8_t
    {
        PacketTooSmall = 0x01,
        InvalidPacketType = 0x02,
    };

    enum class DispatchCodeID : uint8_t
    {
        ModuleNotFound = 0x01,
        ActionNotFound = 0x02,
    };

    enum class BodyControlCodeID : uint8_t
    {
        ControlModeChangeFailed = 0x01,
        ProviderMissing = 0x02,
        InputApplyFailed = 0x03,
    };

    enum class WiFiCallbackCodeID : uint8_t
    {
        ScanContextMissing = 0x01,
    };

    /** <API_REF>
     * @error 0x02010101 PacketTooSmall
     * @desc The received protocol packet is shorter than its required header.
     * @fix This is probably a firmware bug, or a wrong protocol message. Update your SDK, or double-check your protocol implementation if you are using your own.
     * @payload length int32 The received packet length in bytes.
     */
    class ErrorEventPacketTooSmall : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPacketTooSmall(int32_t length) :
            ErrorEventBuilder(Error::ModuleID::Protocol, SubmoduleID::PacketValidation, PacketValidationCodeID::PacketTooSmall, Error::ErrorSeverity::Trace)
        {
            appendPayload(length);
        }
    };

    /** <API_REF>
     * @error 0x02010201 InvalidPacketType
     * @desc The received protocol packet has an unsupported type.
     * @fix This is probably a firmware bug, or a wrong protocol message. Update your SDK, or double-check your protocol implementation if you are using your own.
     * @payload type uint8 The unsupported packet type value.
     */
    class ErrorEventInvalidPacketType : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventInvalidPacketType(uint8_t type) :
            ErrorEventBuilder(Error::ModuleID::Protocol, SubmoduleID::PacketValidation, PacketValidationCodeID::InvalidPacketType, Error::ErrorSeverity::Trace)
        {
            appendPayload(type);
        }
    };

    /** <API_REF>
     * @error 0x02020101 ModuleNotFound
     * @desc The requested protocol module is not registered.
     * @fix This is probably a firmware bug, or a wrong protocol message. Update your SDK, or double-check your protocol implementation if you are using your own.
     * @payload moduleId int32 The requested module identifier.
     */
    class ErrorEventModuleNotFound : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventModuleNotFound(int32_t moduleId) :
            ErrorEventBuilder(Error::ModuleID::Protocol, SubmoduleID::Dispatch, DispatchCodeID::ModuleNotFound, Error::ErrorSeverity::Trace)
        {
            appendPayload(moduleId);
        }
    };

    /** <API_REF>
     * @error 0x02020201 ActionNotFound
     * @desc The requested action is not registered for its protocol module.
     * @fix This is probably a firmware bug, or a wrong protocol message. Update your SDK, or double-check your protocol implementation if you are using your own.
     * @payload actionId int32 The requested action identifier.
     */
    class ErrorEventActionNotFound : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventActionNotFound(int32_t actionId) :
            ErrorEventBuilder(Error::ModuleID::Protocol, SubmoduleID::Dispatch, DispatchCodeID::ActionNotFound, Error::ErrorSeverity::Trace)
        {
            appendPayload(actionId);
        }
    };

    /** <API_REF>
     * @error 0x02040101 ScanContextMissing
     * @desc The Wi-Fi scan callback was invoked without its expected context.
     * @fix This is a firmware bug. If you are a developer, check the protocol wifi scan implementation. If not, please report this issue. 
     */
    class ErrorEventScanContextMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventScanContextMissing() :
            ErrorEventBuilder(Error::ModuleID::Protocol, SubmoduleID::WiFiCallback, WiFiCallbackCodeID::ScanContextMissing, Error::ErrorSeverity::Trace)
        {
        }
    };
}
