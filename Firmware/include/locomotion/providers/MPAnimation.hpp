#pragma once
#include "common/utils.hpp"
#include "locomotion/providers/MotionProvider.hpp"
#include <functional>

#include <vector>
struct AnimationSequence
{
    struct AnimationFrame
    {
        float duration; // Blend duration from the previous frame to this frame in seconds
        BodyJointState jointState; // Joint state for this frame
    };

    std::vector<AnimationFrame> frames;
};

class MPAnimation : public MotionProvider
{
public:
    constexpr static const char* TAG = "MPAnimation";
    constexpr static ControlMode GetType() { return ControlMode::Unknown; } // Unknown because it shouldn't be used directly, it's a transition state
    ControlMode getType() const override { return MPAnimation::GetType(); }

    MPAnimation() = default;
    MPAnimation(const AnimationSequence& animation);
    virtual ~MPAnimation() = default;

    /**
     * @brief Set a callback function to be called when the animation finishes playing.
     * @param callback The callback function to be called when the animation finishes.
     * @note The callback will be called from the control loop context, so it should be fast and non-blocking.
     */
    MPAnimation* onFinished(std::function<void()> callback);

protected:
    Status onCreate() override;
    
    Status onReset() override;
    
    Status onDestroy() override;

    Status onTick(float dt) override;

private:
    AnimationSequence currentAnimation;

    int currentFrameIndex = 0;
    float frameTimeElapsed = 0.0f;

    std::function<void()> finishedCallback;

    AnimationSequence::AnimationFrame feedbackSnapshot; // Snapshot of the joint state at the start of the animation for blending
};