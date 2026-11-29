#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include <esp_system.h>

namespace Protocol
{
namespace Motor
{
    constexpr uint8_t MODULE_ID = 0x06;

    /** <API_REF>
     * @module motor 0x06
     * @action setDutyCycle 0x00
     * @desc Sets the duty cycle of a motor.
     * @arg joint_id uint8 ID of the joint to set the duty cycle for.
     * @arg duty_cycle float32 Duty cycle to set in ms (between 0.0 and 5.0).
     * @impl nope
     */
    static void SetDutyCycle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t joint_id;
        // if (reader.read(joint_id) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // float duty_cycle;
        // if (reader.read(duty_cycle) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }
        // ::MotorController& motor = joint->getMotorController();
        
        // if (MotorDriver::SetDutyCycle(motor.getMotorChannel(), duty_cycle) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::UnknownError);
        //     return;
        // }
        // if (MotorDriver::SendData() != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::UnknownError);
        //     return;
        // }

        // ctx.respond(ResponseStatus::Ok);
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module motor 0x06
     * @action getDutyCycle 0x01
     * @desc Gets the current duty cycle of a motor.
     * @arg joint_id uint8 ID of the joint to get the duty cycle for.
     * @result duty_cycle float32 Current duty cycle in ms (between 0.0 and 5.0).
     * @impl nope
     */
    static void GetDutyCycle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t joint_id;
        // if (reader.read(joint_id) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }
        // ::MotorController& motor = joint->getMotorController();

        // float duty_cycle;
        // if (MotorDriver::GetDutyCycle(motor.getMotorChannel(), duty_cycle) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::UnknownError);
        //     return;
        // }

        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &duty_cycle, sizeof(duty_cycle));
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module motor 0x06
     * @action getFeedbackVoltage 0x02
     * @desc Gets the feedback voltage of a motor.
     * @arg joint_id uint8 ID of the joint to get the feedback voltage for.
     * @result voltage float32 Feedback voltage in volts.
     * @impl nope
     */
    static void GetFeedbackVoltage(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t joint_id;
        // if (reader.read(joint_id) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }
        // ::MotorController& motor = joint->getMotorController();

        // float voltage;
        // if (MotorDriver::GetFeedbackVoltage(motor.getMotorChannel(), voltage) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::UnknownError);
        //     return;
        // }

        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &voltage, sizeof(voltage));
        ctx.respond(ResponseStatus::NotImplemented);
    }


    static ActionCallback actions[] = {
        SetDutyCycle,           // 0x00
        GetDutyCycle,           // 0x01
        GetFeedbackVoltage,     // 0x02
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}