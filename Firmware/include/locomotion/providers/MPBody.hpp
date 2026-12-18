#pragma once
#include "common/utils.hpp"
#include "locomotion/providers/MotionProvider.hpp"
#include "locomotion/providers/MPBody/GaitPlanner.hpp"
#include "locomotion/providers/MPBody/KinematicsEngine.hpp"
#include "common/PID.hpp"
#include "common/IPC.hpp"

/**
 * @brief Motion provider for the MPBody locomotion system (ControlMode == Body).
 */
class MPBody : public MotionProvider
{
public:
    /// @brief Input structure for the MPBody motion provider
    struct Input
    {
        /// @brief Desired body velocity command (x[m/s], y[m/s], z[rad/s])
        Vec3f body_vel;
        /// @brief Desired body rotation command (x[rad], y[rad], z[rad])
        Vec3f body_rot;
        /// @brief Desired body position command (x[m], y[m], z[m])
        Vec3f body_pos;
    };

    constexpr static const char* TAG = "MPBody";
    constexpr static ControlMode GetType() { return ControlMode::Body; }
    ControlMode getType() const override { return MPBody::GetType(); }

    MPBody();
    virtual ~MPBody() = default;

    /**
     * @brief Set the input command for the MPBody motion provider.
     * @param input The input structure containing the desired body velocity and rotation commands.
     * @return Status code indicating success or failure of the operation.
     */
    Status setInput(const Input& input);

    /**
     * @brief Set the gait config for the MPBody motion provider.
     * @param config The gait config object to apply
     * @return Status code indicating success or failure of the operation.
     */
    Status setGaitConfig(const GaitPlanner::GaitConfig& config);

    /**
     * @brief Get the last input command set for the MPBody motion provider.
     * @return The last input command.
     */
    Input getLastInput();

    /**
     * @brief Get the current gait config used by this motion provider
     * @return The current gait config
     */
    GaitPlanner::GaitConfig getCurrentConfig();

protected:

    Status onCreate() override;
    
    Status onReset() override;
    
    Status onDestroy() override;

    Status onTick(float dt) override;

private:
    GaitPlanner gaitPlanner;
    KinematicsEngine kinematicsEngine;

    Vec3f rotation;
    PID pid_roll;
    PID pid_pitch;

    IPC::ThreadSafeData<Input> input_data;
    IPC::ThreadSafeData<GaitPlanner::GaitConfig> pending_config;
    Input input;
    GaitPlanner::GaitConfig config;
};