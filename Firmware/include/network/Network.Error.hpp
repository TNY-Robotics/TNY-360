#pragma once

#include "common/Error.hpp"

namespace NetworkErrors
{
    enum class SubmoduleID : uint8_t
    {
        DNS = 0x01,
        WebServer = 0x02,
        File = 0x03,
        WebSocket = 0x04,
    };

    enum class DNSCodeID : uint8_t
    {
        DNSSocketCreateFailed = 0x01,
        DNSSocketBindFailed = 0x02,
        DNSCallbackTaskCreateFailed = 0x03,
    };

    enum class WebServerCodeID : uint8_t
    {
        WebServerStartFailed = 0x01,
        WebContentMissing = 0x02,
    };

    enum class FileCodeID : uint8_t
    {
        FileReadFailed = 0x01,
        FileCreateFailed = 0x02,
        FileUploadFailed = 0x03,
        FileDeleteFailed = 0x04,
        FileRenameFailed = 0x05,
    };

    enum class WebSocketCodeID : uint8_t
    {
        WebSocketSendFailed = 0x01,
        WebSocketStartFailed = 0x02,
        WebSocketAllocateFailed = 0x03,
        WebSocketQueueFailed = 0x04,
        WebSocketReceiveFailed = 0x05,
        WebSocketMessageTooLarge = 0x06,
    };

    /** <API_REF>
     * @error 0x18010101 DNSSocketCreateFailed
     * @desc The DNS server socket could not be created.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDNSSocketCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDNSSocketCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::DNS, DNSCodeID::DNSSocketCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18010201 DNSSocketBindFailed
     * @desc The DNS server socket could not be bound.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDNSSocketBindFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDNSSocketBindFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::DNS, DNSCodeID::DNSSocketBindFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18010301 DNSCallbackTaskCreateFailed
     * @desc The DNS callback task could not be created.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDNSCallbackTaskCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDNSCallbackTaskCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::DNS, DNSCodeID::DNSCallbackTaskCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18020101 WebServerStartFailed
     * @desc The web server could not be started.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebServerStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebServerStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebServer, WebServerCodeID::WebServerStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18020201 WebContentMissing
     * @desc The web interface files could not be found in the filesystem, the robot switched to safe mode interface.
     * @fix This is probably due to a wrong chip flashing, or a wrong configuration. Please check the robot configuration or reflash the chip with the correct firmware / filesystem.
     */
    class ErrorEventWebContentMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventWebContentMissing() :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebServer, WebServerCodeID::WebContentMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x18030101 FileReadFailed
     * @desc The requested web file could not be read.
     * @fix This is probably a wrong file path. Double check that the requested file exists in the filesystem, and that the path is correct.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFileReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFileReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::File, FileCodeID::FileReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18030201 FileCreateFailed
     * @desc The uploaded file could not be created.
     * @fix This is probably a firmware bug, or a filesystem partition issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFileCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFileCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::File, FileCodeID::FileCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18030301 FileUploadFailed
     * @desc The uploaded file could not be written.
     * @fix Either the filesystem is full, or the file could not be written to the disk because of a disk error. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFileUploadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFileUploadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::File, FileCodeID::FileUploadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18030401 FileDeleteFailed
     * @desc The requested file could not be deleted.
     * @fix This is probably a firmware bug, a filesystem partition issue (wrong configuration?). Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFileDeleteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFileDeleteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::File, FileCodeID::FileDeleteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18030501 FileRenameFailed
     * @desc The uploaded file could not be renamed.
     * @fix This is probably a firmware bug, or a filesystem partition issue (wrong configuration?). Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventFileRenameFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventFileRenameFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::File, FileCodeID::FileRenameFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040101 WebSocketSendFailed
     * @desc A WebSocket message could not be sent.
     * @fix The websocket connection may have been closed, the message may be too large, or the websocket if overloaded. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketSendFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketSendFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketSendFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040201 WebSocketStartFailed
     * @desc The WebSocket service could not be started.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040301 WebSocketAllocateFailed
     * @desc Memory for the WebSocket operation could not be allocated.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketAllocateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketAllocateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketAllocateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040401 WebSocketQueueFailed
     * @desc A WebSocket message could not be queued.
     * @fix The websocket connection may be overloaded. Try to reduce the number of messages sent, or increase the queue size. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketQueueFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketQueueFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketQueueFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040501 WebSocketReceiveFailed
     * @desc A WebSocket message could not be received.
     * @fix The websocket connection may be closed, or the message may be corrupted. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketReceiveFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketReceiveFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketReceiveFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x18040601 WebSocketMessageTooLarge
     * @desc The WebSocket message exceeds the supported size.
     * @fix The message may be too large for the websocket connection. Try to reduce the message size, or use a different communication method. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWebSocketMessageTooLarge : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWebSocketMessageTooLarge(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Network, SubmoduleID::WebSocket, WebSocketCodeID::WebSocketMessageTooLarge, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

}
