#pragma once
#include "common/utils.hpp"
#include "locomotion/providers/MotionProvider.hpp"
#include "locomotion/Joint.hpp"
#include "common/IPC.hpp"

/**
 * @brief Motion provider for the MPJoint locomotion system (ControlMode == Joint).
 */
class MPJoint : public MotionProvider
{
public:
    /// @brief Input structure for the MPJoint motion provider
    struct Input
    {
        float joint_angles_rad[14]; ///< Target joint angles in radians for each joint
    };

    constexpr static const char* TAG = "MPJoint";
    constexpr static ControlMode GetType() { return ControlMode::Joints; }
    ControlMode getType() const override { return MPJoint::GetType(); }

    MPJoint();
    virtual ~MPJoint() = default;

    /**
     * @brief Set the input command for the MPJoint motion provider.
     * @param input The input structure containing the desired body velocity and rotation commands.
     * @return Status code indicating success or failure of the operation.
     */
    Status setInput(const Input& input);

    Status setJointTargetAngle(Joint::Id joint_id, float angle_rad);

    /**
     * @brief Get the last input command set for the MPJoint motion provider.
     * @return The last input command.
     */
    Input getLastInput();

protected:

    Status onCreate() override;
    
    Status onReset() override;
    
    Status onDestroy() override;

    Status onTick(float dt) override;

private:
    IPC::ThreadSafeData<Input> input_data;
    Input input;
};