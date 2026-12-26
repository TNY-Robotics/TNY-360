#pragma once
#include "common/utils.hpp"
#include "locomotion/providers/MotionProvider.hpp"
#include "locomotion/Joint.hpp"
#include "common/IPC.hpp"

/**
 * @brief Motion provider for the MPMotor locomotion system (ControlMode == Motors).
 */
class MPMotor : public MotionProvider
{
public:
    /// @brief Input structure for the MPMotor motion provider
    struct Input
    {
        float motors_pwm[static_cast<size_t>(Joint::Id::Count)]; ///< PWM duty cycle in milliseconds for each motor
    };

    constexpr static const char* TAG = "MPMotor";
    constexpr static ControlMode GetType() { return ControlMode::Motors; }
    ControlMode getType() const override { return MPMotor::GetType(); }

    MPMotor();
    virtual ~MPMotor() = default;

    /**
     * @brief Set the input command for the MPMotor motion provider.
     * @param input The input structure containing the desired pwm duty cycles for the motors.
     * @return Status code indicating success or failure of the operation.
     */
    Status setInput(const Input& input);

    /**
     * @brief Set one motor duty cycle.
     * @param joint_id The id of the motor's joint
     * @param duty_cycle The duty cycle in milliseconds (typically between 0.5 and 2.5)
     */
    Status setMotorDutyCycle(Joint::Id joint_id, float duty_cycle);

    /**
     * @brief Get the last input command set for the MPMotor motion provider.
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