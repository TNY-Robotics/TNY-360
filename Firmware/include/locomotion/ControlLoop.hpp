#pragma once
#include "common/utils.hpp"
#include "common/Log.hpp"
#include "locomotion/ControlLoop.Error.hpp"
#include "driver/gptimer.h"
#include "locomotion/providers/MotionProvider.hpp"

class ControlLoop
{
public:
    constexpr static const char* TAG = "ControlLoop";

    ControlLoop();

    /**
     * @brief Initializes the Control Loop.
     * @return Error code indicating success or failure.
     */
    Status init();

    /**
     * @brief Deinitializes the Control Loop.
     * @return Error code indicating success or failure.
     */
    Status deinit();

    /**
     * @brief Starts the control loop 
     */
    Status start();

    /**
     * @brief Stops the control loop
     */
    Status stop();

    /**
     * @brief Checks if the control loop is currently running.
     * @return true if the control loop is running, false otherwise.
     */
    bool isRunning() const;

    /**
     * @brief Sets the control mode of the robot.
     * @param mode The control mode to set.
     * @param force_reload Force the underlying motion provider to be changed, even if the control mode is the same as before
     * @return Error code indicating success or failure.
     */
    Status setControlMode(ControlMode mode, bool force_reload = false);

    /**
     * @brief Gets the current control mode of the robot.
     * @return The current control mode.
     */
    const ControlMode& getControlMode() const;

    /**
     * @brief Enables all legs and ears of the body smoothly, slowing down the joints to avoid sudden movements.
     * @note This methods creates a new FreeRTOS task to handle the process. It will return immediately, run in background, and finish in [returnValue] seconds.
     * @return Time estimate for the smooth enable process in seconds, -1 if an error occurred.
     */
    float enableSmooth();

    /**
     * @brief Disables all legs and ears of the body smoothly, moving into a safe position before disabling the joints.
     * @note This methods creates a new FreeRTOS task to handle the process. It will return immediately, run in background, and finish in [returnValue] seconds.
     * @return Time estimate for the smooth disable process in seconds, -1 if an error occurred.
     */
    float disableSmooth();

    /**
     * @brief Gets the current motion provider used by the control loop.
     * @return Pointer to the current motion provider, nullptr if none is set or the wrong type.
     */
    template <typename T = MotionProvider>
    T* getMotionProvider()
    {
        MotionProvider* mp = pending_motion_provider_flag ? pending_motion_provider : motion_provider;
        if (!mp) {
            LOG_ERROR(TAG, "No motion provider is currently set");
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventNoProvider());
            return nullptr;
        }
        if (mp->getType() != T::GetType()) {
            LOG_ERROR(TAG, "Motion provider type mismatch. Expected [%d], got [%d]", T::GetType(), mp->getType());
            Error::RegisterErrorEvent(ControlLoopErrors::ErrorEventProviderTypeMismatch(static_cast<uint8_t>(mp->getType()), static_cast<uint8_t>(T::GetType())));
            return nullptr;
        }
        return static_cast<T*>(mp);
    }

    /**
     * @brief Internal Task for Control loop at 50 Hz.
     * @return Error code indicating success or failure.
     */
    Status control_task();
    
private:
    /**
     * @brief Sets the current motion provider to be used by the control loop.
     * @param provider Pointer to the motion provider to set.
     * @return Error code indicating success or failure.
     * @note DO NOT USE THIS FUNCTION TO SET "TRADITIONAL" MOTION PROVIDERS. Use setControlMode() instead.
     * @note The Control Loop takes ownership of the motion provider and will manage its lifecycle. Do not delete the motion provider after passing it to this function.
     */
    Status askMotionProvider(MotionProvider* provider);

    /// @brief Sets the current motion provider to be used by the control loop.
    /// @note INTERNAL METHOD. NOT LIFE-CYCLE-SAFE. Use askMotionProvider() instead.
    /// @return Error code indicating success or failure.
    Status set_pending_motion_provider();

    /// @brief Creates the internal task for the control loop.
    /// @return Error code indicating success or failure.
    Status create_internal_task();

    /// @brief Flag indicating if the control loop is initialized.
    bool initialized;
    /// @brief Control loop timer handle.
    gptimer_handle_t timer = NULL;

    /// @brief Flag indicating if the robot has fallen (and is in recovery mode).
    bool fallen = false;

    /// @brief Current motion provider in use by the control loop.
    MotionProvider* motion_provider = nullptr;
    /// @brief New motion provider to be set at the end of the current control loop tick.
    MotionProvider* pending_motion_provider = nullptr;
    /// @brief Flag to indicate that a new motion provider is pending to be set.
    bool pending_motion_provider_flag = false;

    /// @brief Current control mode of the robot (default : Body).
    ControlMode control_mode = ControlMode::Unknown;
};