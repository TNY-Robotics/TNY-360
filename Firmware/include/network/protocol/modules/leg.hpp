#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include "common/RPC.hpp"
#include "locomotion/Leg.hpp"
#include "Robot.hpp"
#include <esp_system.h>

namespace Protocol
{
namespace Leg
{
    constexpr uint8_t MODULE_ID = 0x04;

    /** <API_REF>
     * @module leg 0x04
     * @action setEnabled 0x00
     * @desc Sets the enabled state of the joints in a leg.
     * @arg leg_id uint8 ID of the leg to set the enabled state for.
     * @arg enabled_flag uint8 Bitfield representing the enabled state of each joint (bit 0 = hip, bit 1 = knee, bit 2 = ankle).
     * @impl done
     */
    static void SetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        uint8_t enabledFlag;
        if (reader.read(enabledFlag) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        RPC::ExecuteThreadSafe<Status>([enabledFlag, legId](){
            Status err;
            for (int i = 0; i < (int) ::Leg::JointId::Count; i++)
            {
                bool isEnabled = (enabledFlag & (1 << i)) != 0;
                Joint& joint = Robot::GetInstance().getBody().getLeg((::Leg::Id)legId).getJoint((::Leg::JointId)i);
                if (isEnabled) err = joint.enable();
                else err = joint.disable();
                if (err != Status::Ok) return err;
            }
            return Status::Ok;
        }, [ctx](Status err){
            if (err != Status::Ok)
                ctx.respond(ResponseStatus::InvalidArgs);
            else ctx.respond(ResponseStatus::Ok);
        });
    }

    /** <API_REF>
     * @module leg 0x04
     * @action getEnabled 0x01
     * @desc Gets the enabled state of the joints in a leg.
     * @arg leg_id uint8 ID of the leg to get the enabled state for.
     * @result enabled_flag uint8 Bitfield representing the enabled state of each joint (bit 0 = hip, bit 1 = knee, bit 2 = ankle).
     * @impl done
     */
    static void GetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        RPC::ExecuteThreadSafe<uint8_t>([legId]() {
            uint8_t enabledFlag = 0;
            for (int i = 0; i < (int) ::Leg::JointId::Count; i++)
            {
                Joint& joint = Robot::GetInstance().getBody().getLeg((::Leg::Id)legId).getJoint((::Leg::JointId)i);
                if (joint.isEnabled())
                {
                    enabledFlag |= (1 << i);
                }
            }
            return enabledFlag;
        }, [ctx](uint8_t enabledFlag){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &enabledFlag, sizeof(enabledFlag));
        });
    }

    /** <API_REF>
     * @module leg 0x04
     * @action setTargetPosition 0x02
     * @desc Sets the target position of a leg.
     * @arg leg_id uint8 ID of the leg to set the position for.
     * @arg x_m float32 X coordinate of the target position in meters.
     * @arg y_m float32 Y coordinate of the target position in meters.
     * @arg z_m float32 Z coordinate of the target position in meters.
     * @impl nope
     */
    static void SetTargetPosition(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        float x_m, y_m, z_m;
        if (reader.read(x_m) != Status::Ok || reader.read(y_m) != Status::Ok || reader.read(z_m) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // FIXME : Implement
        // Check if control mode is Leg, if not, get all target positions, set control mode to leg, and init all target legs positions
        // then, set the target position of this leg.

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module leg 0x04
     * @action getTargetPosition 0x03
     * @desc Gets the target position of a leg.
     * @arg leg_id uint8 ID of the leg to get the target position for.
     * @result pos Vec3f Target position of the leg in meters.
     * @impl todo
     */
    static void GetTargetPosition(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // FIXME : Implement logic to retrieve the target position of the leg (IK) [no need to be in leg control mode]

        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module leg 0x04
     * @action getCurrentPosition 0x04
     * @desc Gets the current position of a leg.
     * @arg leg_id uint8 ID of the leg to get the current position for.
     * @result pos Vec3f Current position of the leg in meters.
     * @impl todo
     */
    static void GetCurrentPosition(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // FIXME : Implement logic to retrieve the current position of the leg (IK) [no need to be in leg control mode]

        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module leg 0x04
     * @action getGrounded 0x05
     * @desc Gets whether a leg is currently grounded.
     * @arg leg_id uint8 ID of the leg to get the grounded state for.
     * @result grounded bool Whether the leg is currently grounded.
     * @impl done
     */
    static void GetGrounded(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);
        
        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        bool grounded = Robot::GetInstance().getBody().getLeg((::Leg::Id) legId).isGrounded();
        ctx.respond(ResponseStatus::Ok, (uint8_t*) &grounded, sizeof(grounded));
    }

    /** <API_REF>
     * @module leg 0x04
     * @action getGroundSensorVoltage 0x06
     * @desc Gets the voltage of the ground sensor for a leg.
     * @arg leg_id uint8 ID of the leg to get the ground sensor voltage for.
     * @result voltage float32 The voltage of the ground sensor in volts.
     * @impl todo
     */
    static void GetGroundSensorVoltage(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);
        
        uint8_t legId;
        if (reader.read(legId) != Status::Ok || legId >= (int) ::Leg::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // FIXME : Implement Leg::getConfig() to do below code
        // AnalogDriver::Channel channel = Robot::GetInstance().getBody().getLeg((::Leg::Id) legId).getConfig().contact_channel;
        // float voltage = AnalogDriver::GetVoltage(channel);
        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &voltage, sizeof(voltage));
        ctx.respond(ResponseStatus::NotImplemented);
    }


    static ActionCallback actions[] = {
        SetEnabled,                // 0x00
        GetEnabled,                // 0x01
        SetTargetPosition,         // 0x02
        GetTargetPosition,         // 0x03
        GetCurrentPosition,        // 0x04
        GetGrounded,               // 0x05
        GetGroundSensorVoltage,    // 0x06
        // TODO : Calibration (ground sensor calibration)
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}