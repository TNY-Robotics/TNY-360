#pragma once
#include "network/protocol/Protocol.hpp"
#include "locomotion/providers/MPBody.hpp"
#include "common/BinaryReader.hpp"
#include "common/Log.hpp"
#include "common/RPC.hpp"
#include "network/protocol/Protocol.Error.hpp"
#include "Robot.hpp"
#include <esp_system.h>

namespace Protocol
{
namespace Body
{
    constexpr uint8_t MODULE_ID = 0x03;

    /** <API_REF>
     * @module body 0x03
     * @action setEnabled 0x00
     * @desc Sets the enabled state of the body joints.
     * @arg enabled_flag uint16 Bitfield representing the enabled state of each joint (see JointId).
     * @impl done
     */
    static void SetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);
        uint16_t enabledFlag;
        if (reader.read(enabledFlag) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        RPC::ExecuteThreadSafe<Status>([enabledFlag](){
            Status err;
            for (int i = 0; i < (int) ::Joint::Id::Count; i++)
            {
                bool isEnabled = (enabledFlag & (1 << i)) != 0;
                ::Joint* joint = ::Joint::GetJoint((::Joint::Id) i);
                if (joint == nullptr) continue;
                if (isEnabled) err = joint->enable();
                else err = joint->disable();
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
     * @module body 0x03
     * @action getEnabled 0x01
     * @desc Gets the enabled state of the body joints.
     * @result enabled_flag uint16 Bitfield representing the enabled state of each joint (see JointId).
     * @impl done
     */
    static void GetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        RPC::ExecuteThreadSafe<uint16_t>([]() {
            uint16_t enabledFlag = 0;
            for (int i = 0; i < (int) ::Joint::Id::Count; i++)
            {
                ::Joint* joint = ::Joint::GetJoint((::Joint::Id) i);
                if (joint != nullptr && joint->isEnabled())
                    enabledFlag |= (1 << i);
            }
            return enabledFlag;
        }, [ctx](uint16_t enabledFlag){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &enabledFlag, sizeof(enabledFlag));
        });
    }

    /** <API_REF>
     * @module body 0x03
     * @action enableSmooth 0x02
     * @desc Enables the whole body smoothly, going slowly into stand position.
     * @result time float32 Estimated time in seconds for the smooth enable to complete.
     * @impl done
     */
    static void EnableSmooth(const RequestContext& ctx, const uint8_t* payload)
    {
        float time = Robot::GetInstance().getControlLoop().enableSmooth();
        ctx.respond(ResponseStatus::Ok, (uint8_t*) &time, sizeof(time));
    }

    /** <API_REF>
     * @module body 0x03
     * @action disableSmooth 0x03
     * @desc Disables the whole body smoothly, going slowly to a rest position before disabling all joints.
     * @result time float32 Estimated time in seconds for the smooth disable to complete.
     * @impl done
     */
    static void DisableSmooth(const RequestContext& ctx, const uint8_t* payload)
    {
        float time = Robot::GetInstance().getControlLoop().disableSmooth();
        ctx.respond(ResponseStatus::Ok, (uint8_t*) &time, sizeof(time));
    }

    /** <API_REF>
     * @module body 0x03
     * @action setTargetVelocity 0x04
     * @desc Sets the target velocity of the robot's body.
     * @arg vel Vec3f Target velocity of the body (x[m/s], y[m/s], z[rad/s]).
     * @impl done
     */
    static void SetTargetVelocity(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);
        
        // get arguments
        float x_ms, y_ms, z_rads;
        if (reader.read(x_ms) != Status::Ok || reader.read(y_ms) != Status::Ok || reader.read(z_rads) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // check that we are in body control mode, if not, set it
        if (Robot::GetInstance().getControlLoop().getControlMode() != ControlMode::Body)
        {
            if (Status err = Robot::GetInstance().getControlLoop().setControlMode(ControlMode::Body); err != Status::Ok)
            {
                LOG_ERROR(TAG, "Failed to set control mode to Body");
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        // get the motion provider (if not correct, return error)
        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) {
            LOG_ERROR(TAG, "Failed to get MPBody motion provider");
            ctx.respond(ResponseStatus::Failure);
            return;
        }

        // get the last input (for missing fields)
        MPBody::Input lastInput = mp->getLastInput();

        // set motion provider command
        Status err = mp->setInput(MPBody::Input{
            .body_vel = Vec3f(x_ms, y_ms, z_rads),
            .body_rot = lastInput.body_rot,
            .body_pos = lastInput.body_pos,
        });
        if (err != Status::Ok) {
            LOG_ERROR(TAG, "Failed to set input for MPBody");
            ctx.respond(ResponseStatus::Failure);
            return;
        }
        
        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module body 0x03
     * @action getTargetVelocity 0x05
     * @desc Gets the target velocity of the robot's body.
     * @result vel Vec3f Target velocity of the body (x[m/s], y[m/s], z[rad/s]).
     * @impl done
     */
    static void GetTargetVelocity(const RequestContext& ctx, const uint8_t* payload)
    {
        // get the motion provider (if not correct, return error)
        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) { ctx.respond(ResponseStatus::InvalidState); return; }

        // get the last input
        MPBody::Input lastInput = mp->getLastInput();

        ctx.respond(ResponseStatus::Ok, (uint8_t*) &lastInput.body_vel, sizeof(lastInput.body_vel));
    }

    /** <API_REF>
     * @module body 0x03
     * @action getCurrentVelocity 0x06
     * @desc Gets the current velocity of the robot's body (odometry).
     * @result x_ms float32 X velocity in meters per second.
     * @result y_ms float32 Y velocity in meters per second.
     * @result z_rads float32 Rotational velocity around Z axis in radians per second.
     * @impl nope
     */
    static void GetCurrentVelocity(const RequestContext& ctx, const uint8_t* payload)
    {
        // FIXME : Implement logic to retrieve the current velocity of the robot's body
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module body 0x03
     * @action setTargetPosture 0x07
     * @desc Sets the target posture of the robot's body.
     * @arg pos Vec3f position in meters (in ground frame).
     * @arg rot Vec3f rotation in radians (Euler XYZ).
     * @impl done
     */
    static void SetTargetPosture(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        Vec3f pos, rot;
        if (reader.read(pos) != Status::Ok || reader.read(rot) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // check that we are in body control mode, if not, set it
        if (Robot::GetInstance().getControlLoop().getControlMode() != ControlMode::Body)
        {
            if (Robot::GetInstance().getControlLoop().setControlMode(ControlMode::Body) != Status::Ok)
            {
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        // get the motion provider (if not correct, return error)
        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) { ctx.respond(ResponseStatus::InvalidState); return; }

        // get the last input (for missing fields)
        MPBody::Input lastInput = mp->getLastInput();

        // set motion provider command
        Status err = mp->setInput(MPBody::Input{
            .body_vel = lastInput.body_vel,
            .body_rot = rot,
            .body_pos = pos,
        });
        if (err != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module body 0x03
     * @action getTargetPosture 0x08
     * @desc Gets the target posture of the robot's body.
     * @result pos Vec3f position of the body in meters (in ground frame).
     * @result rot Vec3f rotation of the body in radians (Euler XYZ).
     * @impl done
     */
    static void GetTargetPosture(const RequestContext& ctx, const uint8_t* payload)
    {
        // get the motion provider (if not correct, return error)
        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) { ctx.respond(ResponseStatus::InvalidState); return; }

        // get the last input
        MPBody::Input lastInput = mp->getLastInput();

        Vec3f res[2] = { lastInput.body_pos, lastInput.body_rot };
        ctx.respond(ResponseStatus::Ok, (uint8_t*) res, sizeof(res));
    }

    /** <API_REF>
     * @module body 0x03
     * @action getCurrentPosture 0x09
     * @desc Gets the current posture of the robot's body.
     * @result pos Vec3f position of the body in meters.
     * @result rot Vec3f rotation of the body in radians (Euler XYZ).
     * @impl nope
     */
    static void GetCurrentPosture(const RequestContext& ctx, const uint8_t* payload)
    {
        // FIXME : Implement logic to retrieve the current posture of the robot's body (IK)
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module body 0x03
     * @action setGaitConfig 0x0A
     * @desc Sets the gait configuration for body movements.
     * @arg gait_config GaitPlanner::GaitConfig The gait configuration to set.
     * @impl done
     */
    static void SetGaitConfig(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);
        GaitPlanner::GaitConfig config;
        
        if (reader.read<float>(config.step_freq_hz) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read<float>(config.duty_factor) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read<float>(config.step_height_m) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read<float>(config.stance_depth_m) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read<float>(config.leg_spread_m.x) != Status::Ok || reader.read<float>(config.leg_spread_m.y) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        uint8_t gait_type;
        if (reader.read<uint8_t>(gait_type) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        config.gait_type = static_cast<GaitPlanner::GaitType>(gait_type);

        // if not in body mode, switch
        if (Robot::GetInstance().getControlLoop().getControlMode() != ControlMode::Body)
        {
            if (Robot::GetInstance().getControlLoop().setControlMode(ControlMode::Body) != Status::Ok)
            {
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) { ctx.respond(ResponseStatus::InvalidState); return; }

        if (mp->setGaitConfig(config) != Status::Ok)
        {
            ctx.respond(ResponseStatus::Failure);
            return;
        }
        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module body 0x03
     * @action getGaitConfig 0x0B
     * @desc Gets the gait configuration for body movements.
     * @result gait_config GaitPlanner::GaitConfig The gait configuration to get.
     * @impl done
     */
    static void GetGaitConfig(const RequestContext& ctx, const uint8_t* payload)
    {
        // if not in body mode, switch
        if (Robot::GetInstance().getControlLoop().getControlMode() != ControlMode::Body)
        {
            if (Robot::GetInstance().getControlLoop().setControlMode(ControlMode::Body) != Status::Ok)
            {
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        MPBody* mp = Robot::GetInstance().getControlLoop().getMotionProvider<MPBody>();
        if (!mp) { ctx.respond(ResponseStatus::InvalidState); return; }

        GaitPlanner::GaitConfig config = mp->getCurrentConfig();

        uint8_t buffer[sizeof(GaitPlanner::GaitConfig)];
        BinaryWriter writer(buffer, sizeof(GaitPlanner::GaitConfig));
        
        if (writer.write(config.step_freq_hz) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.duty_factor) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.step_height_m) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.stance_depth_m) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.leg_spread_m.x) != Status::Ok || writer.write(config.leg_spread_m.y) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(static_cast<uint8_t>(config.gait_type)) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        
        ctx.respond(ResponseStatus::Ok, buffer, writer.getOffset());
    }


    static ActionCallback actions[] = {
        SetEnabled,                // 0x00
        GetEnabled,                // 0x01
        EnableSmooth,              // 0x02
        DisableSmooth,             // 0x03
        SetTargetVelocity,         // 0x04
        GetTargetVelocity,         // 0x05
        GetCurrentVelocity,        // 0x06
        SetTargetPosture,          // 0x07
        GetTargetPosture,          // 0x08
        GetCurrentPosture,         // 0x09
        SetGaitConfig,             // 0x0A
        GetGaitConfig,             // 0x0B
        // TODO : Calibration (center of gravity calibration)
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}