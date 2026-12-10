#include "network/protocol/Protocol.hpp"
#include "network/protocol/Protocol.Error.hpp"
#include "common/Log.hpp"

#include "network/protocol/modules/system.hpp"
#include "network/protocol/modules/body.hpp"
#include "network/protocol/modules/leg.hpp"
#include "network/protocol/modules/joint.hpp"
#include "network/protocol/modules/motor.hpp"
#include "network/protocol/modules/imu.hpp"
#include "network/protocol/modules/power.hpp"
#include "network/protocol/modules/face.hpp"
#include "network/protocol/modules/i2c.hpp"
#include "network/protocol/modules/wifi.hpp"
#include "network/protocol/modules/error.hpp"
#include "network/protocol/modules/diagnostic.hpp"

namespace Protocol
{
    Dispatcher dispatcher;
}

Status Protocol::Init()
{
    System::Register(dispatcher);
    Body::Register(dispatcher);
    Leg::Register(dispatcher);
    Joint::Register(dispatcher);
    Motor::Register(dispatcher);
    IMU::Register(dispatcher);
    Power::Register(dispatcher);
    Face::Register(dispatcher);
    I2C::Register(dispatcher);
    WiFi::Register(dispatcher);
    Error::Register(dispatcher);
    Diagnostic::Register(dispatcher);
    // ErrorHandle(ErrorStruct::ProtocolInitFailed);
    return Status::Ok;
}

Status Protocol::Deinit()
{
    return Status::Ok;
}

Protocol::Dispatcher& Protocol::GetDispatcher()
{
    return dispatcher;
}


void Protocol::Dispatcher::registerModule(uint8_t module_id, ActionCallback* actions, uint8_t nb_actions) {
    this->modules[module_id].actions = actions;
    this->modules[module_id].nb_actions = nb_actions;
}

void Protocol::Dispatcher::handlePacket(ITransport* transport, void* context, const uint8_t* buffer, size_t len) {
    if (len < sizeof(MessageHeader))
    {
        LOG_ERROR(TAG, "Packet is too small (%u < %d)", len, sizeof(MessageHeader));
        ::Error::RegisterErrorEvent(ProtocolErrors::ErrorEventPacketTooSmall(static_cast<int32_t>(len)));
        return;
    }

    const MessageHeader* header = reinterpret_cast<const MessageHeader*>(buffer);
    
    if (header->type != MessageType::Request)
    {
        LOG_ERROR(TAG, "Packet isn't of type request (%u != 1)", header->type);
        ::Error::RegisterErrorEvent(ProtocolErrors::ErrorEventInvalidPacketType(static_cast<uint8_t>(header->type)));
        return;
    }

    RequestContext ctx = {
        .transport = transport,
        .transport_context = context,
        .msg_id = header->msg_id,
        .expected_len = header->length
    };
    
    uint8_t module_id = header->cmd_id & 0xFF;
    uint8_t action_id = (header->cmd_id >> 8) & 0xFF;

    Module& mod = modules[module_id];
    if (mod.actions == nullptr) {
        LOG_ERROR(TAG, "Module %u not found", module_id);
        ::Error::RegisterErrorEvent(ProtocolErrors::ErrorEventModuleNotFound(module_id));
        ctx.respond(ResponseStatus::UnknownModule);
        return; 
    }

    if (action_id >= mod.nb_actions || mod.actions[action_id] == nullptr) {
        LOG_ERROR(TAG, "Action %u not found in module %u", action_id, module_id);
        ::Error::RegisterErrorEvent(ProtocolErrors::ErrorEventActionNotFound(action_id));
        ctx.respond(ResponseStatus::UnknownAction);
        return;
    }
    const uint8_t* payload = buffer + sizeof(MessageHeader);

    mod.actions[action_id](ctx, payload);
}