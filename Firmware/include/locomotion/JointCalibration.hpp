#pragma once
#include "common/utils.hpp"
#include "common/Error.hpp"
#include "locomotion/Joint.hpp"

namespace JointCalibration
{
    /** <API_REF>
     * @type JointCalibration::CalibrationStateFlag
     * @desc Calibration state of a joint.
     * @value UNCALIBRATED The joint is not calibrated. Default values used.
     * @value CALIBRATING The joint is currently being calibrated (see CalibrationState::progress).
     * @value CALIBRATED The joint is calibrated.
     * @value ERROR An error occurred during calibration (see CalibrationState::error_id).
     */
    enum class CalibrationStateFlag : uint8_t
    {
        /// @brief The joint is not calibrated. Default values used.
        UNCALIBRATED = 0,
        /// @brief The joint is currently being calibrated (see CalibrationState::progress).
        CALIBRATING = 1,
        /// @brief The joint is calibrated.
        CALIBRATED = 2,
        /// @brief An error occurred during calibration (see CalibrationState::error_id).
        ERROR = 3,
    };

    /** <API_REF>
     * @type JointCalibration::CalibrationState
     * @desc Calibration state of a joint.
     * @field flag JointCalibration::CalibrationStateFlag Current calibration state of the joint (flag).
     * @field progress float32 Progress of the calibration (0.0 to 1.0).
     * @field error_id uint16 Error event id, only valid if an error occurred.
     */
    struct CalibrationState
    {
        /// @brief Current calibration state of the joint (flag)
        CalibrationStateFlag flag = CalibrationStateFlag::UNCALIBRATED;
        /// @brief Progress of the calibration (0.0 to 1.0)
        float progress = 0.0f;
        /// @brief Error event id, only valid if an error occurred
        uint16_t error_id;
    };

    /** <API_REF>
     * @type JointCalibration::CalibrationData
     * @desc Calibration data of a motor.
     * @field dc_min float32 Minimum Duty Cycle value corresponding to the minimum physical position of the motor.
     * @field dc_max float32 Maximum Duty Cycle value corresponding to the maximum physical position of the motor.
     * @field dc_deadband float32 Deadband width in Duty Cycle unit.
     * @field fb_min float32 Feedback value corresponding to the minimum physical position of the motor.
     * @field fb_max float32 Feedback value corresponding to the maximum physical position of the motor.
     * @field fb_noise float32 Feedback noise level in Volt (standard deviation).
     * @field fb_latency_ms float32 Latency between command and movement in ms.
     * @field fb_inverted bool Flag indicating whether the feedback is inverted or not.
     * @field max_veloc float32 Maximum velocity of the motor in range/s (range = [max bound - min bound]).
     * @field max_accel float32 Maximum acceleration of the motor in range/s^2 (range = [max bound - min bound]).
     */
    struct CalibrationData
    {
        /// @brief Minimum Duty Cycle value corresponding to the minimum physical position of the motor
        MotorDriver::Value dc_min = 0.5f;
        /// @brief Maximum Duty Cycle value corresponding to the maximum physical position of the motor
        MotorDriver::Value dc_max = 2.5f;
        /// @brief Deadband width in Duty Cycle unit
        MotorDriver::Value dc_deadband = 0;
        /// @brief Feedback value corresponding to the minimum physical position of the motor
        AnalogDriver::Value fb_min = 0.5f;
        /// @brief Feedback value corresponding to the maximum physical position of the motor
        AnalogDriver::Value fb_max = 2.8f;
        /// @brief Feedback noise level in Volt (standard deviation)
        AnalogDriver::Value fb_noise = 0;
        /// @brief Latency between command and movement in ms
        float fb_latency_ms = 0;
        /// @brief Flag indicating whether the feedback is inverted (low voltage for max position, high voltage for min position)
        bool fb_inverted = false;
        /// @brief Maximum velocity of the motor (in progress per second, where progress is the distance between min and max bound)
        float max_veloc = 0.f;
        /// @brief Maximum acceleration of the motor (in progress per second squared, where progress is the distance between min and max bound)
        float max_accel = 0.f;
    };

    /**
     * @brief Initialize the JointCalibration module (if already initialized, will only load joint calibration).
     * @param joint The joint to initialize the calibration for.
     * @return Error code indicating success or failure.
     */
    Status Init(Joint::Id joint);

    /**
     * @brief Deinitialize the JointCalibration module.
     * @return Error code indicating success or failure.
     */
    Status Deinit();

    /**
     * @brief Start the calibration process for a specific joint.
     * @param joint The joint to calibrate.
     * @return Error code indicating success or failure.
     * @note This function will start the calibration process on a separate task and will return immediately.
     * @note Use `GetJointCalibrationState` to see calibration progress and state.
     */
    Status StartJointCalibration(Joint::Id joint);

    /**
     * @brief Stop the calibration process if running.
     * @return Error code indicating success or failure.
     * @note This function will stop the calibration process and reset the calibration data for the current joint.
     */
    Status StopJointCalibration();

    /**
     * @brief Get a joint's calibration state
     * @param joint The joint to get the calibration state for.
     * @return The calibration state of the joint.
     */
    const CalibrationState& GetJointCalibrationState(Joint::Id joint);

    /**
     * @brief Get a joint's calibration data
     * @param joint The joint to get the calibration data for.
     * @return The calibration data of the joint.
     */
    const CalibrationData& GetJointCalibrationData(Joint::Id joint);

    /**
     * @brief Set the calibration data for a specific joint.
     * @param joint The joint to set the calibration data for.
     * @param data The CalibrationData object to set
     * @param save Should the data be saved in NVS for future use
     * @return Error code indicating success or failure.
     */
    Status SetJointCalibrationData(Joint::Id joint, CalibrationData& data, bool save = true);

    /**
     * @brief Delete the calibration data for a specific joint.
     * @param joint The joint to delete the calibration data for.
     * @param save Should the deletion be saved in NVS or not
     * @return Error code indicating success or failure.
     */
    Status DeleteJointCalibrationData(Joint::Id joint, bool save = true);
}
