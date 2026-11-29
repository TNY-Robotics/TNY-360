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

    MPBody() = default;
    virtual ~MPBody() = default;

    ControlMode getType() const override;

    /**
     * @brief Set the input command for the MPBody motion provider.
     * @param input The input structure containing the desired body velocity and rotation commands.
     * @return Status code indicating success or failure of the operation.
     */
    Status setInput(const Input& input);

    /**
     * @brief Get the last input command set for the MPBody motion provider.
     * @param input Reference to an Input structure to be filled with the last input command.
     * @return Status code indicating success or failure of the operation.
     */
    Status getLastInput(Input& input);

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
};