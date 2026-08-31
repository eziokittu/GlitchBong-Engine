#pragma once

#include "glitchbong/math/Rect.hpp"

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace gb {

struct AnimationFrame {
    Rect source{};
    float durationSeconds = 0.1F;
};

class AnimationClip final {
public:
    AnimationClip() = default;
    explicit AnimationClip(std::vector<AnimationFrame> frames, bool looping = true)
        : frames_(std::move(frames)), looping_(looping) {}

    [[nodiscard]] const std::vector<AnimationFrame>& frames() const noexcept { return frames_; }
    [[nodiscard]] bool looping() const noexcept { return looping_; }
    [[nodiscard]] bool empty() const noexcept { return frames_.empty(); }

private:
    std::vector<AnimationFrame> frames_{};
    bool looping_ = true;
};

class Animator final {
public:
    void play(AnimationClip clip, bool restart = true) {
        clip_ = std::move(clip);
        if (restart) {
            reset();
        }
    }

    void reset() noexcept {
        frameIndex_ = 0;
        frameTime_ = 0.0F;
        finished_ = false;
    }

    void update(const float deltaSeconds) noexcept {
        if (clip_.empty() || finished_) {
            return;
        }

        frameTime_ += deltaSeconds;
        const auto& frames = clip_.frames();
        constexpr float minimumFrameTime = 0.0001F;
        while (frameTime_ >= std::max(frames[frameIndex_].durationSeconds, minimumFrameTime)) {
            frameTime_ -= std::max(frames[frameIndex_].durationSeconds, minimumFrameTime);
            ++frameIndex_;
            if (frameIndex_ >= frames.size()) {
                if (clip_.looping()) {
                    frameIndex_ = 0;
                } else {
                    frameIndex_ = frames.size() - 1;
                    finished_ = true;
                    break;
                }
            }
        }
    }

    [[nodiscard]] const AnimationFrame* currentFrame() const noexcept {
        return clip_.empty() ? nullptr : &clip_.frames()[frameIndex_];
    }
    [[nodiscard]] std::size_t frameIndex() const noexcept { return frameIndex_; }
    [[nodiscard]] bool finished() const noexcept { return finished_; }

private:
    AnimationClip clip_{};
    std::size_t frameIndex_ = 0;
    float frameTime_ = 0.0F;
    bool finished_ = false;
};

} // namespace gb
