#pragma once

#include "common/Error.hpp"

enum class JointCalibrationSubmoduleID : uint8_t
{
    Preparation = 0x01,
    Storage = 0x02,
    ControlLoop = 0x03,
    FeedbackInversion = 0x04,
    DeadbandEstimation = 0x05,
    LatencyEstimation = 0x06,
    PhysicalBounds = 0x07,
    CalibrationSequence = 0x08,
    CalibrationTask = 0x09,
};

enum class JointCalibrationPreparationCodeID : uint8_t
{
    JointUnavailable = 0x01,
    MechanicalStopsMissing = 0x02,
    DefaultCalibrationUsed = 0x03,
};

enum class JointCalibrationStorageCodeID : uint8_t
{
    NVSInitFailed = 0x01,
    NVSOpenFailed = 0x02,
    NVSReadFailed = 0x03,
    NVSWriteFailed = 0x04,
    NVSDeleteFailed = 0x05,
};

enum class JointCalibrationControlLoopCodeID : uint8_t
{
    StopFailed = 0x01,
    StartFailed = 0x02,
};

enum class JointCalibrationFeedbackInversionCodeID : uint8_t
{
    DetectionFailed = 0x01,
    MovementDetected = 0x02,
    HighFeedbackNoise = 0x03,
};

enum class JointCalibrationDeadbandCodeID : uint8_t
{
    EstimationFailed = 0x01,
};

enum class JointCalibrationLatencyCodeID : uint8_t
{
    EstimationTimedOut = 0x01,
    SpeedEstimationFallback = 0x02,
};

enum class JointCalibrationBoundsCodeID : uint8_t
{
    PhysicalBoundNotFound = 0x01,
    HistoryFallback = 0x02,
};

enum class JointCalibrationSequenceCodeID : uint8_t
{
    CalibrationFailed = 0x01,
    CalibrationRunFailed = 0x02,
};

enum class JointCalibrationTaskCodeID : uint8_t
{
    TaskCreateFailed = 0x01,
    CalibrationNotRunning = 0x02,
};

/** <API_REF>
 * @error 0x08040101 DetectionFailed
 * @desc Failed to detect if motor feedback is inverted.
 * @fix Check the motor wiring and if the feedback signal is working properly, as well as the robot config file. If the issue persists, you may need to replace the motor.
 * @payload diff float The difference between expected and actual feedback values.
 * @payload noise float The noise level in the feedback signal.
 */
class ErrorEventFeedbackInversionFailed : public Error::ErrorEventBuilder
{
public:
    ErrorEventFeedbackInversionFailed(float diff, float noise) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::FeedbackInversion, JointCalibrationFeedbackInversionCodeID::DetectionFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(diff);
        appendPayload(noise);
    }
};

/** <API_REF>
 * @error 0x08050101 EstimationFailed
 * @desc Failed to estimate the deadband size of a motor.
 * @fix Check the motor wiring and if the feedback signal is working properly, as well as the robot config file. If the issue persists, you may need to replace the motor.
 * @payload collected uint16 The number of valid samples collected during estimation.
 * @payload expected uint16 The expected number of samples for a reliable estimate.
 */
class ErrorEventDeadbandSizeEstimationFailed : public Error::ErrorEventBuilder
{
public:
    ErrorEventDeadbandSizeEstimationFailed(uint16_t collected, uint16_t expected) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::DeadbandEstimation, JointCalibrationDeadbandCodeID::EstimationFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(collected);
        appendPayload(expected);
    }
};

/** <API_REF>
 * @error 0x08060101 EstimationTimedOut
 * @desc Feedback movement was not detected before the latency estimation timeout.
 * @fix Check the motor wiring and if the feedback signal is working properly, as well as the robot config file. If the issue persists, you may need to replace the motor.
 * @payload timeout int32 The timeout reached during latency estimation in milliseconds.
 */
class ErrorEventLatencyTimeout : public Error::ErrorEventBuilder
{
public:
    ErrorEventLatencyTimeout(int32_t timeout) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::LatencyEstimation, JointCalibrationLatencyCodeID::EstimationTimedOut, Error::ErrorSeverity::Trace)
    {
        appendPayload(timeout);
    }
};

/** <API_REF>
 * @error 0x08070101 PhysicalBoundNotFound
 * @desc The physical bound was not detected before reaching the configured duty-cycle limit.
 * @fix Check the joint assembly and if the motor is centered properly. If the issue persists, you may need to replace the motor or the current sensor (power board at the back).
 * @payload direction int8 The search direction (1 for max, -1 for min).
 * @payload bound_value float32 The duty-cycle value at which the search stopped.
 */
class ErrorEventPhysicalBoundNotFound : public Error::ErrorEventBuilder
{
public:
    ErrorEventPhysicalBoundNotFound(int8_t direction, float bound_value) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::PhysicalBounds, JointCalibrationBoundsCodeID::PhysicalBoundNotFound, Error::ErrorSeverity::Trace)
    {
        appendPayload(direction);
        appendPayload(bound_value);
    }
};

/** <API_REF>
 * @error 0x08080103 CalibrationFailed
 * @desc The joint calibration sequence failed.
 * @fix Check the below errors for more details.
 * @payload motor_channel uint8 The motor channel being calibrated.
 * @payload analog_channel uint8 The feedback channel being calibrated.
 */
class ErrorEventJointCalibrationFailed : public Error::ErrorEventBuilder
{
public:
    ErrorEventJointCalibrationFailed(uint8_t motor_channel, uint8_t analog_channel) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::CalibrationSequence, JointCalibrationSequenceCodeID::CalibrationFailed, Error::ErrorSeverity::Error)
    {
        appendPayload(motor_channel);
        appendPayload(analog_channel);
    }
};

/** <API_REF>
 * @error 0x08080201 CalibrationRunFailed
 * @desc The joint calibration sequence returned a failure status.
 * @fix Check the below errors for more details.
 * @payload status int32 The calibration sequence status.
 */
class ErrorEventCalibrationSequenceFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationSequenceFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::CalibrationSequence, JointCalibrationSequenceCodeID::CalibrationRunFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08010101 JointUnavailable
 * @desc The requested joint could not be found for calibration.
 * @fix This is probably a firmware bug, or a wrong configuration. Check below errors for more details.
 * @payload jointId int32 The unavailable joint identifier.
 */
class ErrorEventJointUnavailable : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventJointUnavailable(int32_t jointId) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Preparation, JointCalibrationPreparationCodeID::JointUnavailable, Error::ErrorSeverity::Trace)
    {
        appendPayload(jointId);
    }
};

/** <API_REF>
 * @error 0x08010201 MechanicalStopsMissing
 * @desc Calibration was requested for a joint without configured mechanical stops.
 * @fix This is probably a wrong configuration. Please check the robot configuration if you modified it, or report this issue.
 * @payload jointId int32 The joint identifier.
 */
class ErrorEventMechanicalStopsMissing : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventMechanicalStopsMissing(int32_t jointId) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Preparation, JointCalibrationPreparationCodeID::MechanicalStopsMissing, Error::ErrorSeverity::Trace)
    {
        appendPayload(jointId);
    }
};

/** <API_REF>
 * @error 0x08010301 DefaultCalibrationUsed
 * @desc Stored joint calibration could not be loaded and the default calibration is used.
 * @fix This is probably a firmware bug, or a chip-specific issue. Try running the calibration again to see if the issue persists.
 * @payload jointId uint8 The id of the joint where the error happened
 * @payload status uint8 The status value returned by the calibration load.
 */
class ErrorEventDefaultCalibrationUsed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventDefaultCalibrationUsed(uint8_t jointId, uint8_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Preparation, JointCalibrationPreparationCodeID::DefaultCalibrationUsed, Error::ErrorSeverity::Trace)
    {
        appendPayload(jointId);
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08020101 NVSInitFailed
 * @desc NVS initialization failed during joint calibration.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The NVS initialization status.
 */
class ErrorEventCalibrationNVSInitFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationNVSInitFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Storage, JointCalibrationStorageCodeID::NVSInitFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08020201 NVSOpenFailed
 * @desc The joint calibration NVS namespace could not be opened.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The NVS open status.
 */
class ErrorEventCalibrationNVSOpenFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationNVSOpenFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Storage, JointCalibrationStorageCodeID::NVSOpenFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08020301 NVSReadFailed
 * @desc Joint calibration data could not be read from NVS.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The NVS read status.
 */
class ErrorEventCalibrationNVSReadFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationNVSReadFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Storage, JointCalibrationStorageCodeID::NVSReadFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08020401 NVSWriteFailed
 * @desc Joint calibration data could not be written to NVS.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The NVS write status.
 */
class ErrorEventCalibrationNVSWriteFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationNVSWriteFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Storage, JointCalibrationStorageCodeID::NVSWriteFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08020501 NVSDeleteFailed
 * @desc Joint calibration data could not be deleted from NVS.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The NVS delete status.
 */
class ErrorEventCalibrationNVSDeleteFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationNVSDeleteFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::Storage, JointCalibrationStorageCodeID::NVSDeleteFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08030101 StopFailed
 * @desc The control loop could not be stopped before joint calibration.
 * @fix This is probably a firmware bug. If you are a developer, check the control loop management in calibration. If not, please report this issue.
 * @payload status int32 The control-loop stop status.
 */
class ErrorEventControlLoopStopFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventControlLoopStopFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::ControlLoop, JointCalibrationControlLoopCodeID::StopFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08030201 StartFailed
 * @desc The control loop could not be restarted after joint calibration.
 * @fix This is probably a firmware bug. If you are a developer, check the control loop management in calibration. If not, please report this issue.
 * @payload status int32 The control-loop start status.
 */
class ErrorEventControlLoopStartFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventControlLoopStartFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::ControlLoop, JointCalibrationControlLoopCodeID::StartFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08090101 TaskCreateFailed
 * @desc The joint calibration task could not be created.
 * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
 * @payload status int32 The task creation result.
 */
class ErrorEventCalibrationTaskCreateFailed : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventCalibrationTaskCreateFailed(int32_t status) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::CalibrationTask, JointCalibrationTaskCodeID::TaskCreateFailed, Error::ErrorSeverity::Trace)
    {
        appendPayload(status);
    }
};

/** <API_REF>
 * @error 0x08090201 CalibrationNotRunning
 * @desc Calibration stop was requested while no calibration task was running.
 * @fix This is probably a firmware bug, or a wrong protocol call. If you tried to stop the calibration, please check if it was started before. If not, please report this issue.
 */
class ErrorEventCalibrationNotRunning : public Error::ErrorEventBuilder
{
public:
    ErrorEventCalibrationNotRunning() :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::CalibrationTask, JointCalibrationTaskCodeID::CalibrationNotRunning, Error::ErrorSeverity::Trace)
    {
    }
};

/** <API_REF>
 * @error 0x08040201 MovementDetected
 * @desc Motion was detected during motor feedback inversion calibration.
 * @fix Keep the robot stationary during the calibration step.
 * @payload measurement float32 The measured movement value.
 */
class ErrorEventMovementDetected : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventMovementDetected(float measurement) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::FeedbackInversion, JointCalibrationFeedbackInversionCodeID::MovementDetected, Error::ErrorSeverity::Trace)
    {
        appendPayload(measurement);
    }
};

/** <API_REF>
 * @error 0x08040301 HighFeedbackNoise
 * @desc The feedback noise was too high for motor deadband size estimation.
 * @fix This is just a small warning, the robot will still work, but you may want to check the motor wiring and if the feedback signal is looking good. 
 * @payload noise float32 The measured feedback noise.
 */
class ErrorEventHighFeedbackNoise : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventHighFeedbackNoise(float noise) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::FeedbackInversion, JointCalibrationFeedbackInversionCodeID::HighFeedbackNoise, Error::ErrorSeverity::Trace)
    {
        appendPayload(noise);
    }
};

/** <API_REF>
 * @error 0x08060201 SpeedEstimationFallback
 * @desc The latency calibration used its fallback speed estimate.
 * @fix Speed estimation is not implemented yet, so this is expected. Update the firmware to a newer version when speed estimation is implemented.
 * @payload speed float32 The fallback speed estimate.
 */
class ErrorEventSpeedEstimationFallback : public Error::ErrorEventBuilder
{
public:
    explicit ErrorEventSpeedEstimationFallback(float speed) :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::LatencyEstimation, JointCalibrationLatencyCodeID::SpeedEstimationFallback, Error::ErrorSeverity::Trace)
    {
        appendPayload(speed);
    }
};

/** <API_REF>
 * @error 0x08070201 HistoryFallback
 * @desc Mechanical bounds detection didn't find the start of the detection history (using the first sample as fallback).
 * @fix If you see any issues with the joint calibration, please report this issue. Otherwise, you're all good.
 */
class ErrorEventHistoryFallback : public Error::ErrorEventBuilder
{
public:
    ErrorEventHistoryFallback() :
        ErrorEventBuilder(Error::ModuleID::MotorController, JointCalibrationSubmoduleID::PhysicalBounds, JointCalibrationBoundsCodeID::HistoryFallback, Error::ErrorSeverity::Trace)
    {
    }
};
