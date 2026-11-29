#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include "locomotion/Joint.hpp"
#include "Robot.hpp"
#include "common/Log.hpp"
#include "common/RPC.hpp"
#include <esp_system.h>

namespace Protocol
{
namespace Joint
{
    constexpr uint8_t MODULE_ID = 0x05;

    /** <API_REF>
     * @module joint 0x05
     * @action setEnabled 0x00
     * @desc Sets the enabled state of a joint.
     * @arg joint_id uint8 ID of the joint to set the enabled state for.
     * @arg enabled bool Whether to enable (true) or disable (false) the joint.
     * @impl nope
     */
    static void SetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // bool enabled;
        // if (reader.read(enabled) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // RPC::ExecuteThreadSafe<Status>([joint, enabled](){
        //     Status err;
        //     if (enabled) err = joint->enable();
        //     else err = joint->disable();
        //     return err;
        // }, [ctx](Status err){
        //     if (err != Status::Ok)
        //         ctx.respond(ResponseStatus::InvalidArgs);
        //     else ctx.respond(ResponseStatus::Ok);
        // });
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getEnabled 0x01
     * @desc Gets the enabled state of a joint.
     * @arg joint_id uint8 ID of the joint to get the enabled state for.
     * @result enabled bool Whether the joint is currently enabled.
     * @impl nope
     */
    static void GetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // RPC::ExecuteThreadSafe<bool>([joint](){
        //     return joint->isEnabled();
        // }, [ctx](bool enabled){
        //     ctx.respond(ResponseStatus::Ok, (uint8_t*) &enabled, sizeof(enabled));
        // });
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action setTargetAngle 0x02
     * @desc Sets the target angle of a joint.
     * @arg joint_id uint8 ID of the joint to set the target angle for.
     * @arg angle float32 Target angle in radians.
     * @impl nope
     */
    static void SetTargetAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // float angle;
        // if (reader.read(angle) != Status::Ok)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // // Robot::GetInstance().getDecisionLoop().askJointAngle((::Joint::Id) jointId, angle);
        // ctx.respond(ResponseStatus::Ok);
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getTargetAngle 0x03
     * @desc Gets the target angle of a joint.
     * @arg joint_id uint8 ID of the joint to get the target angle for.
     * @result angle float32 Target angle in radians.
     * @impl nope
     */
    static void GetTargetAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }
        
        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // float targetAngle = Robot::GetInstance().getDecisionLoop().getRobotState().joints[(int) jointId].target_angle_rad;
        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &targetAngle, sizeof(targetAngle));
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
    * @module joint 0x05
    * @action getCurrentAngle 0x04
    * @desc Gets the current angle of a joint.
    * @arg joint_id uint8 ID of the joint to get the current angle for.
    * @result angle float32 current angle in radians.
    * @impl nope
    */
    static void GetCurrentAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // float feedbackAngle = Robot::GetInstance().getDecisionLoop().getRobotState().joints[(int) jointId].feedback_angle_rad;
        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &feedbackAngle, sizeof(feedbackAngle));
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getJointConfig 0x05
     * @desc Gets the configuration of a joint.
     * @arg joint_id uint8 ID of the joint to get the configuration for.
     * @result config JointConfig Configuration of the joint.
     * @impl nope
     */
    static void GetJointConfig(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // uint8_t jointId;
        // if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        // if (joint == nullptr)
        // {
        //     ctx.respond(ResponseStatus::InvalidArgs);
        //     return;
        // }

        // const JointConfig& config = joint->getConfig();
        // ctx.respond(ResponseStatus::Ok, (uint8_t*) &config, sizeof(config));
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action setJointAngles 0x06
     * @desc Sets the target angles of all joints at once.
     * @arg angles float32[14] Target angles for all joints in radians (order: LF hip, LF knee, LF ankle, RF hip, RF knee, RF ankle, LH hip, LH knee, LH ankle, RH hip, RH knee, RH ankle).
     * @impl nope
     */
    static void SetJointAngles(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        // float angles[14];
        // for (int i = 0; i < 14; i++)
        // {
        //     if (reader.read(angles[i]) != Status::Ok)
        //     {
        //         ctx.respond(ResponseStatus::InvalidArgs);
        //         return;
        //     }
        // }

        // for (int i = 0; i < 14; i++)
        // {
        //     if (Robot::GetInstance().getDecisionLoop().askJointAngle((::Joint::Id) i, angles[i]) != Status::Ok)
        //     {
        //         ctx.respond(ResponseStatus::InvalidArgs);
        //         return;
        //     }
        // }
        // ctx.respond(ResponseStatus::Ok);
        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getJointAngles 0x07
     * @desc Gets the feedback angles of all joints at once.
     * @result angles float32[14] Feedback angles for all joints in radians (order: LF hip, LF knee, LF ankle, RF hip, RF knee, RF ankle, LH hip, LH knee, LH ankle, RH hip, RH knee, RH ankle).
     * @impl nope
     */
    static void GetJointAngles(const RequestContext& ctx, const uint8_t* payload)
    {
        // float angles[14];
        // for (int i = 0; i < 14; i++)
        // {
        //     angles[i] = Robot::GetInstance().getDecisionLoop().getRobotState().joints[i].feedback_angle_rad;
        // }
        // ctx.respond(ResponseStatus::Ok, (uint8_t*) angles, sizeof(angles));
        ctx.respond(ResponseStatus::NotImplemented);
    }


    static ActionCallback actions[] = {
        SetEnabled,                // 0x00
        GetEnabled,                // 0x01
        SetTargetAngle,            // 0x02
        GetTargetAngle,            // 0x03
        GetCurrentAngle,           // 0x04
        GetJointConfig,            // 0x05
        SetJointAngles,            // 0x06
        GetJointAngles             // 0x07
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}