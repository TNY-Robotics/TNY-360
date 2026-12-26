#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include "drivers/MotorDriver.hpp"
#include "drivers/AnalogDriver.hpp"
#include "locomotion/providers/MPMotor.hpp"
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
     * @impl done
     */
    static void SetDutyCycle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t joint_id;
        if (reader.read(joint_id) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        float duty_cycle;
        if (reader.read(duty_cycle) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // Motor control mode is dangerous. Don't automatically switch to it (as we do for MPJoint or MPBody).
        // So if the control mode isn't Motors, grrr
        if (Robot::GetInstance().getControlLoop().getControlMode() != ControlMode::Motors)
        {
            ctx.respond(ResponseStatus::InvalidState);
            return;
        }

        MPMotor* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPMotor>();
        if (!mp) { // should not happen since we checked control mode, but just in case
            LOG_ERROR(TAG, "Failed to get MPMotor motion provider");
            ctx.respond(ResponseStatus::Failure);
            return;
        }

        if (Status err = mp->setMotorDutyCycle(joint->getId(), duty_cycle); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to execute setMotorDutyCycle, error [%s]", StatusToString(err));
            ctx.respond(ResponseStatus::Failure);
            return;
        }

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module motor 0x06
     * @action getDutyCycle 0x01
     * @desc Gets the current duty cycle of a motor.
     * @arg joint_id uint8 ID of the joint to get the duty cycle for.
     * @result duty_cycle float32 Current duty cycle in ms (between 0.0 and 5.0).
     * @impl done
     */
    static void GetDutyCycle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t joint_id;
        if (reader.read(joint_id) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        uint8_t index = joint->getConfig().motor_driver_index;

        // Ask MotorDriver for the current PWM, but in control loop context to avoid thread issues
        Status err = RPC::ExecuteThreadSafe<float>([index]() {
            float duty_cycle = 0.f;
            if (Status err = MotorDriver::GetDutyCycle(index, duty_cycle); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Error getting duty cycle for channel index %u, error [%s]", index, StatusToString(err));
                return -1.f;
            }
            return duty_cycle;
        }, [ctx](float duty_cycle){
            if (duty_cycle < 0) { ctx.respond(ResponseStatus::Failure); }
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &duty_cycle, sizeof(duty_cycle));
        });

        if (err != Status::Ok) // failed ? return failure
        {
            LOG_ERROR(TAG, "Failed to start ExecuteThreadSafe call from GetDutyCycle API endpoint, error [%s]", StatusToString(err));
            ctx.respond(ResponseStatus::Failure);
        }
    }

    /** <API_REF>
     * @module motor 0x06
     * @action getFeedbackVoltage 0x02
     * @desc Gets the feedback voltage of a motor.
     * @arg joint_id uint8 ID of the joint to get the feedback voltage for.
     * @result voltage float32 Feedback voltage in volts.
     * @impl done
     */
    static void GetFeedbackVoltage(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t joint_id;
        if (reader.read(joint_id) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) joint_id);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        uint8_t index = joint->getConfig().analog_reader_index;

        // Ask AnalogDriver for the voltage, but in control loop context to avoid thread issues
        Status err = RPC::ExecuteThreadSafe<float>([index]() {
            float voltage = 0.f;
            if (Status err = AnalogDriver::GetVoltage(index, voltage); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Error getting voltage for channel index %u, error [%s]", index, StatusToString(err));
                return -1.f;
            }
            return voltage;
        }, [ctx](float voltage){
            if (voltage < 0) { ctx.respond(ResponseStatus::Failure); }
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &voltage, sizeof(voltage));
        });

        if (err != Status::Ok) // failed ? return failure
        {
            LOG_ERROR(TAG, "Failed to start ExecuteThreadSafe call from GetDutyCycle API endpoint, error [%s]", StatusToString(err));
            ctx.respond(ResponseStatus::Failure);
        }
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