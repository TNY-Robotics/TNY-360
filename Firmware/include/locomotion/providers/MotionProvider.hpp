#pragma once
#include "common/utils.hpp"
#include "locomotion/utils.hpp"

/** <API_REF>
 * @type ControlMode
 * @desc The control mode for the robot.
 * @value Unknown Unknown control mode, used for special cases or errors
 * @value Body High-level control mode, using body velocity and pose (body pose)
 * @value Legs Medium-level control mode, using legs target position (foot position)
 * @value Joints Low-level control mode, using joints target position (joint angles)
 * @value Motors Hardware-level control mode, using pwm duty cycle for motors (direct control)
 */
enum class ControlMode : uint8_t
{
    /// @brief Unknown control mode, used for special cases or errors
    Unknown = 0,
    /// @brief High-level control mode, using body velocity and pose (body pose)
    Body = 1,
    /// @brief Medium-level control mode, using legs target position (foot position)
    Legs = 2,
    /// @brief Low-level control mode, using joints target position (joint angles)
    Joints = 3,
    /// @brief Hardware-level control mode, using pwm duty cycle for motors (direct control)
    Motors = 4,
};

class MotionProvider
{
public:
    MotionProvider() = default;
    virtual ~MotionProvider() = default;

    /**
     * @brief Get the type of the motion provider.
     * @return The control mode of the motion provider.
     */
    virtual ControlMode getType() const = 0;

    /**
     * @brief Get whether the motion provider is currently in use by the control loop.
     * @return True if the motion provider is in use, false otherwise.
     */
    bool isUsed() const { return used; }

    /**
     * @brief Create the motion provider.
     * @return Status code indicating success or failure of the operation.
     */
    Status create();

    /**
     * @brief Reset the motion provider (after fall recovery for example).
     * @return Status code indicating success or failure of the operation.
     */
    Status reset();

    /**
     * @brief Destroy the motion provider.
     * @return Status code indicating success or failure of the operation.
     */
    Status destroy();

    /**
     * @brief Execute the motion provider to update the motion.
     * @param intent Current motion intent (input from the control loop).
     * @param dt Delta time in seconds since the last tick.
     * @return Status code indicating success or failure of the operation.
     */
    Status tick(float dt);
    
protected:
    /**
     * @brief Called when the motion provider is created. Use this to initialize any resources.
     * @return Status code indicating success or failure of the operation.
     */
    virtual Status onCreate() = 0;

    /**
     * @brief Called when the motion provider is reset (after fall recovery for example).
     * @return Status code indicating success or failure of the operation.
     */
    virtual Status onReset() = 0;

    /**
     * @brief Called when the motion provider is destroyed. Use this to clean up any resources.
     * @return Status code indicating success or failure of the operation.
     */
    virtual Status onDestroy() = 0;

    /**
     * @brief Called on each control loop tick to update the motion.
     * @param dt Delta time in seconds since the last tick.
     * @return Status code indicating success or failure of the operation.
     */
    virtual Status onTick(float dt) = 0;

private:
    /// @brief Whether the motion provider is currently in use by the control loop.
    bool used = false;
};