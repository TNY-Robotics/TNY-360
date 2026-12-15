#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include "common/BinaryWriter.hpp"
#include "locomotion/Joint.hpp"
#include "locomotion/providers/MPJoint.hpp"
#include "locomotion/JointCalibration.hpp"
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
     * @impl done
     */
    static void SetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        bool enabled;
        if (reader.read(enabled) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        Status err = RPC::ExecuteThreadSafe<Status>([joint, enabled](){
            Status err;
            if (enabled) err = joint->enable();
            else err = joint->disable();
            return err;
        }, [ctx](Status err){
            if (err != Status::Ok)
                ctx.respond(ResponseStatus::InvalidArgs);
            else ctx.respond(ResponseStatus::Ok);
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getEnabled 0x01
     * @desc Gets the enabled state of a joint.
     * @arg joint_id uint8 ID of the joint to get the enabled state for.
     * @result enabled bool Whether the joint is currently enabled.
     * @impl done
     */
    static void GetEnabled(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        Status err = RPC::ExecuteThreadSafe<bool>([joint](){
            return joint->isEnabled();
        }, [ctx](bool enabled){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &enabled, sizeof(enabled));
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action setTargetAngle 0x02
     * @desc Sets the target angle of a joint.
     * @arg joint_id uint8 ID of the joint to set the target angle for.
     * @arg angle float32 Target angle in radians.
     * @impl done
     */
    static void SetTargetAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        float angle;
        if (reader.read(angle) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ControlLoop& ctrl = Robot::GetInstance().getControlLoop();
        if (ctrl.getControlMode() != ControlMode::Joints)
        {
            // Switch to Joint control mode
            if (Status err = ctrl.setControlMode(ControlMode::Joints); err != Status::Ok)
            {
                LOG_ERROR(::Joint::TAG, "Failed to switch to Joint control mode with error: %s", StatusToString(err));
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        MPJoint* mp_joint = ctrl.getMotionProvider<MPJoint>();
        if (!mp_joint)
        {
            LOG_ERROR(::Joint::TAG, "Failed to get MPJoint motion provider");
            ctx.respond(ResponseStatus::Failure);
            return;
        }

        if (Status err = mp_joint->setJointTargetAngle((::Joint::Id)jointId, angle); err != Status::Ok)
        {
            LOG_ERROR(::Joint::TAG, "Failed to set joint target angle with error: %s", StatusToString(err));
            ctx.respond(err == Status::InvalidArgs ? ResponseStatus::InvalidArgs : ResponseStatus::Failure);
            return;
        }

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getTargetAngle 0x03
     * @desc Gets the target angle of a joint.
     * @arg joint_id uint8 ID of the joint to get the target angle for.
     * @result angle float32 Target angle in radians.
     * @impl done
     */
    static void GetTargetAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }
        
        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }
        
        Status err = RPC::ExecuteThreadSafe<float>([joint](){
            return joint->getTargetAngle();
        }, [ctx](float angle){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &angle, sizeof(angle));
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
    * @module joint 0x05
    * @action getCurrentAngle 0x04
    * @desc Gets the current angle of a joint.
    * @arg joint_id uint8 ID of the joint to get the current angle for.
    * @result angle float32 current angle in radians.
    * @impl done
    */
    static void GetCurrentAngle(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        Status err = RPC::ExecuteThreadSafe<float>([joint](){
            return joint->getCurrentAngle();
        }, [ctx](float angle){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &angle, sizeof(angle));
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getConfig 0x05
     * @desc Gets the configuration of a joint.
     * @arg joint_id uint8 ID of the joint to get the configuration for.
     * @result config JointConfig Configuration of the joint.
     * @impl done
     */
    static void GetConfig(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        ::Joint* joint = ::Joint::GetJoint((::Joint::Id) jointId);
        if (joint == nullptr)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        const JointConfig& config = joint->getConfig();

        // Using binary writer here because of padding and alignment issues with the struct.
        uint8_t buffer[sizeof(JointConfig)];
        BinaryWriter writer(buffer, sizeof(buffer));
        if (writer.write(config.motor_driver_index) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.analog_reader_index) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.min_angle_rad) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.max_angle_rad) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.is_inverted) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.has_feedback) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.has_mechanical_stops) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.min_stop_rad) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(config.max_stop_rad) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }

        ctx.respond(ResponseStatus::Ok, buffer, writer.getOffset());
    }

    /** <API_REF>
     * @module joint 0x05
     * @action setTargetAngles 0x06
     * @desc Sets the target angles of all joints at once.
     * @arg angles float32[14] Target angles for all joints in radians (order: see Joint::Id enum).
     * @impl nope
     */
    static void SetTargetAngles(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        float angles[14];
        for (int i = 0; i < 14; i++)
        {
            if (reader.read(angles[i]) != Status::Ok)
            {
                ctx.respond(ResponseStatus::InvalidArgs);
                return;
            }
        }

        ControlLoop& ctrl = Robot::GetInstance().getControlLoop();
        if (ctrl.getControlMode() != ControlMode::Joints)
        {
            // Switch to Joint control mode
            if (Status err = ctrl.setControlMode(ControlMode::Joints); err != Status::Ok)
            {
                LOG_ERROR(::Joint::TAG, "Failed to switch to Joint control mode with error: %s", StatusToString(err));
                ctx.respond(ResponseStatus::Failure);
                return;
            }
        }

        MPJoint* mp_joint = ctrl.getMotionProvider<MPJoint>();
        if (!mp_joint)
        {
            LOG_ERROR(::Joint::TAG, "Failed to get MPJoint motion provider");
            ctx.respond(ResponseStatus::Failure);
            return;
        }

        MPJoint::Input input;
        for (int i = 0; i < 14; i++)
            input.joint_angles_rad[i] = angles[i];

        if (Status err = mp_joint->setInput(input); err != Status::Ok)
        {
            LOG_ERROR(::Joint::TAG, "Failed to set joint target angles with error: %s", StatusToString(err));
            ctx.respond(err == Status::InvalidArgs ? ResponseStatus::InvalidArgs : ResponseStatus::Failure);
            return;
        }

        ctx.respond(ResponseStatus::NotImplemented);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getTargetAngles 0x07
     * @desc Gets the target angles of all joints at once.
     * @result angles float32[14] Target angles for all joints in radians (order: see Joint::Id enum).
     * @impl done
     */
    static void GetTargetAngles(const RequestContext& ctx, const uint8_t* payload)
    {
        struct JointAngles {
            float angles[14];
        };
        Status err = RPC::ExecuteThreadSafe<JointAngles>([](){
            JointAngles angles;
            for (int i = 0; i < 14; i++)
            {
                ::Joint* joint = ::Joint::GetJoint((::Joint::Id) i);
                if (joint != nullptr) angles.angles[i] = joint->getTargetAngle();
                else angles.angles[i] = 0.0f; // Default value if joint is not found
            }
            return angles;
        }, [ctx](JointAngles angles){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &angles.angles, sizeof(angles.angles));
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getCurrentAngles 0x08
     * @desc Gets the feedback angles of all joints at once.
     * @result angles float32[14] Feedback angles for all joints in radians (order: see Joint::Id enum).
     * @impl done
     */
    static void GetCurrentAngles(const RequestContext& ctx, const uint8_t* payload)
    {
        struct JointAngles {
            float angles[14];
        };
        Status err = RPC::ExecuteThreadSafe<JointAngles>([](){
            JointAngles angles;
            for (int i = 0; i < 14; i++)
            {
                ::Joint* joint = ::Joint::GetJoint((::Joint::Id) i);
                if (joint != nullptr) angles.angles[i] = joint->getCurrentAngle();
                else angles.angles[i] = 0.0f; // Default value if joint is not found
            }
            return angles;
        }, [ctx](JointAngles angles){
            ctx.respond(ResponseStatus::Ok, (uint8_t*) &angles.angles, sizeof(angles.angles));
        });
        if (err != Status::Ok) ctx.respond(ResponseStatus::Failure);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getCalibrationState 0x09
     * @desc Get the current calibration state of a joint.
     * @arg joint_id uint8 ID of the joint to get the calibration state for.
     * @result state JointCalibration::CalibrationState Current calibration state of the joint.
     * @impl done
     */
    static void GetCalibrationState(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        const JointCalibration::CalibrationState& state = JointCalibration::GetJointCalibrationState((::Joint::Id) jointId);

        uint8_t buffer[sizeof(JointCalibration::CalibrationState)];
        BinaryWriter writer(buffer, sizeof(buffer));
        if (writer.write((uint8_t)state.flag) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(state.progress) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(state.error_id) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }

        ctx.respond(ResponseStatus::Ok, buffer, writer.getOffset());
    }

    /** <API_REF>
     * @module joint 0x05
     * @action getCalibrationData 0x0A
     * @desc Get the calibration data of a joint.
     * @arg joint_id uint8 ID of the joint to get the calibration data for.
     * @result data JointCalibration::CalibrationData Calibration data of the joint.
     * @impl done
     */
    static void GetCalibrationData(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        const JointCalibration::CalibrationData& data = JointCalibration::GetJointCalibrationData((::Joint::Id) jointId);

        uint8_t buffer[sizeof(JointCalibration::CalibrationData)];
        BinaryWriter writer(buffer, sizeof(buffer));
        if (writer.write(data.dc_min) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.dc_max) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.dc_deadband) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.fb_min) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.fb_max) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.fb_noise) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.fb_latency_ms) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.fb_inverted) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.max_veloc) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }
        if (writer.write(data.max_accel) != Status::Ok) { ctx.respond(ResponseStatus::Failure); return; }

        ctx.respond(ResponseStatus::Ok, buffer, writer.getOffset());
    }

    /** <API_REF>
     * @module joint 0x05
     * @action setCalibrationData 0x0B
     * @desc Set the calibration data of a joint (NOTE : For manual calibration only).
     * @arg joint_id uint8 ID of the joint to set the calibration data for.
     * @arg data JointCalibration::CalibrationData The new calibration data for the joint.
     * @impl done
     */
    static void SetCalibrationData(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        JointCalibration::CalibrationData data;
        if (reader.read(data.dc_min) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.dc_max) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.dc_deadband) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.fb_min) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.fb_max) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.fb_noise) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.fb_latency_ms) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.fb_inverted) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.max_veloc) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }
        if (reader.read(data.max_accel) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }

        if (Status err = JointCalibration::SetJointCalibrationData((::Joint::Id) jointId, data, true); err != Status::Ok)
        {
            switch (err)
            {
                case Status::InvalidArgs: ctx.respond(ResponseStatus::InvalidArgs); break;
                case Status::InvalidState: ctx.respond(ResponseStatus::InvalidState); break;
                case Status::NotFound: ctx.respond(ResponseStatus::NotFound); break;
                default: ctx.respond(ResponseStatus::Failure); break;
            }
        }
        else ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action deleteCalibrationData 0x0C
     * @desc Delete the calibration data of a joint.
     * @arg joint_id uint8 ID of the joint to delete the calibration data for.
     * @impl done
     */
    static void DeleteCalibrationData(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        if (Status err = JointCalibration::DeleteJointCalibrationData((::Joint::Id) jointId, true); err != Status::Ok)
        {
            switch (err)
            {
                case Status::InvalidArgs: ctx.respond(ResponseStatus::InvalidArgs); break;
                case Status::InvalidState: ctx.respond(ResponseStatus::InvalidState); break;
                case Status::NotFound: ctx.respond(ResponseStatus::NotFound); break;
                default: ctx.respond(ResponseStatus::Failure); break;
            }
        }

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action startCalibration 0x0D
     * @desc Start the calibration process for a joint (NOTE : Use getCalibrationState to follow the progress).
     * @arg joint_id uint8 ID of the joint to start the calibration process for.
     * @impl done
     */
    static void StartCalibration(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t jointId;
        if (reader.read(jointId) != Status::Ok || jointId >= (int) ::Joint::Id::Count)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        if (Status err = JointCalibration::StartJointCalibration((::Joint::Id) jointId); err != Status::Ok)
        {
            switch (err)
            {
                case Status::InvalidArgs: ctx.respond(ResponseStatus::InvalidArgs); break;
                case Status::InvalidState: ctx.respond(ResponseStatus::InvalidState); break;
                case Status::NotFound: ctx.respond(ResponseStatus::NotFound); break;
                default: ctx.respond(ResponseStatus::Failure); break;
            }
        }
        else ctx.respond(ResponseStatus::Ok);
        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module joint 0x05
     * @action stopCalibration 0x0E
     * @desc Stop any ongoing calibration process for a joint
     * @impl done
     */
    static void StopCalibration(const RequestContext& ctx, const uint8_t* payload)
    {
        if (Status err = JointCalibration::StopJointCalibration(); err != Status::Ok)
            ctx.respond(ResponseStatus::Failure);
        else ctx.respond(ResponseStatus::Ok);
    }


    static ActionCallback actions[] = {
        SetEnabled,                // 0x00
        GetEnabled,                // 0x01
        SetTargetAngle,            // 0x02
        GetTargetAngle,            // 0x03
        GetCurrentAngle,           // 0x04
        GetConfig,                 // 0x05
        SetTargetAngles,           // 0x06
        GetTargetAngles,           // 0x07
        GetCurrentAngles,          // 0x08
        GetCalibrationState,       // 0x09
        GetCalibrationData,        // 0x0A
        SetCalibrationData,        // 0x0B
        DeleteCalibrationData,     // 0x0C
        StartCalibration,          // 0x0D
        StopCalibration,           // 0x0E
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}