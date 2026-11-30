#pragma once
#include "common/utils.hpp"
#include "common/config.hpp"

namespace Protocol
{
    constexpr const char* TAG = "Protocol";

    // NOTE ON PROTOCOL VERSION 
    // - Patch is for bug fixes, same API
    // - Minor is for new features, same API (SDKs will warn that new features are available)
    // - Major is for breaking changes (modifications, deletions), different API (SDKs will warn that the API is incompatible)
    /** <API_REF>
     * @version 2.0.0
     */
    constexpr uint8_t PROTOCOL_VERSION[3] = { 2, 0, 0 }; // Major, Minor, Patch

    /// @brief Response status codes for protocol messages
    enum class ResponseStatus: uint16_t
    {
        /// @brief Everything is OK
        Ok,
        /// @brief Something's wrong, but we don't know what
        UnknownError,
        /// @brief The specified module ID is unknown
        UnknownModule,
        /// @brief The specified action ID is unknown
        UnknownAction,
        /// @brief The provided arguments are invalid
        InvalidArgs,
        /// @brief The request is invalid in the current state
        InvalidState,
        /// @brief The requested resource was not found
        NotFound,
        /// @brief The operation failed because of an internal problem (memory, hardware, etc.)
        Failure,
        /// @brief The operation is not implemented
        NotImplemented,
    };

    /// @brief Type of a protocol message
    enum class MessageType: uint8_t
    {
        /// @brief Message is a request from the client to the robot
        Request = 1,
        /// @brief Message is a response from the robot to the client
        Response = 2,
        /// @brief Message is an event (stream or notification) from the robot
        Event = 3
    };

    /// @brief Header of a protocol message
    struct MessageHeader
    {
        /// @brief Type of the message (Request, Response, Event)
        MessageType type;
        /// @brief Unique message ID for request/response matching
        uint16_t msg_id;
        union
        {
            /// @brief Command ID (module+action) for request messages
            uint16_t cmd_id;
            /// @brief Response status for response messages
            ResponseStatus status;
            /// @brief Event ID for event messages
            uint16_t event_id;
        };
        /// @brief Length of the payload in bytes
        uint16_t length;
    } __attribute__((packed));

    /// @brief Interface for a transport layer to send protocol responses
    class ITransport {
    public:
        /**
         * @brief Send a response message over the transport
         * @param context Transport-specific context (e.g., connection handle)
         * @param header Header of the response message
         * @param payload Pointer to the payload data (can be nullptr if length is 0)
         */
        virtual void sendResponse(void* context, const MessageHeader& header, const uint8_t* payload) = 0;
    };

    /// @brief Context for handling a protocol request
    struct RequestContext {
        /// @brief Transport layer to send responses
        ITransport* transport;
        /// @brief Transport-specific context (e.g., connection handle)
        void* transport_context;
        /// @brief Unique message ID for request/response matching
        uint16_t msg_id;
        /// @brief Expected length of the payload in bytes
        uint16_t expected_len;

        /// @brief Helper function to quickly respond to the request
        void respond(ResponseStatus status, const uint8_t* payload = nullptr, uint16_t len = 0) const {
            MessageHeader res_header = {
                .type = MessageType::Response,
                .msg_id = this->msg_id,
                .status = status,
                .length = len
            };
            if (transport != nullptr)
                transport->sendResponse(transport_context, res_header, payload);
        }
    };

    using ActionCallback = void(*)(const RequestContext& ctx, const uint8_t* payload);

    /// @brief A module in the protocol
    struct Module
    {
        /// @brief Module's list of actions' callbacks
        ActionCallback* actions;
        /// @brief Number of actions in the module
        uint8_t nb_actions;
    };

    /// @brief Dispatcher class handling incoming protocol messages and routing them to the appropriate module/action
    class Dispatcher {
    private:
        /// @brief Array of registered modules, indexed by module ID
        Module modules[256];

    public:
        /**
         * @brief Register a module to the dispatcher
         * @param module_id The ID of the module to register
         * @param actions Array of action callbacks for the module
         * @param nb_actions Number of actions in the module
         */
        void registerModule(uint8_t module_id, ActionCallback* actions, uint8_t nb_actions);

        /**
         * @brief Handle a protocol packet, parse it, and dispatch it to the appropriate module/action
         * @param transport The transport layer to send responses
         * @param context Transport-specific context (e.g., connection handle)
         * @param buffer Pointer to the received packet data
         * @param len Length of the received packet data in bytes
         */
        void handlePacket(ITransport* transport, void* context, const uint8_t* buffer, size_t len);
    };

    /**
     * @brief Initialize the Protocol system
     * @return Error Error code indicating success or failure
     */
    Status Init();

    /**
     * @brief Deinitialize the Protocol system
     * @return Error Error code indicating success or failure
     */
    Status Deinit();

    /**
     * @brief Get the global protocol dispatcher instance
     * @return Reference to the global Dispatcher instance
     */
    Dispatcher& GetDispatcher();
};