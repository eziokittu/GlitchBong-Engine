#pragma once

#include "glitchbong/math/Vec2.hpp"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_scancode.h>

#include <array>

union SDL_Event;

namespace gb {

class Input final {
public:
    void processEvent(const SDL_Event& event) noexcept;
    void consumeTransitions() noexcept;

    [[nodiscard]] bool isDown(SDL_Scancode key) const noexcept;
    [[nodiscard]] bool wasPressed(SDL_Scancode key) const noexcept;
    [[nodiscard]] bool wasReleased(SDL_Scancode key) const noexcept;
    [[nodiscard]] Vec2 pointerPosition() const noexcept { return pointerPosition_; }
    [[nodiscard]] bool isPointerDown() const noexcept { return pointerDown_; }
    [[nodiscard]] bool wasPointerPressed() const noexcept { return pointerPressed_; }
    [[nodiscard]] bool wasPointerReleased() const noexcept { return pointerReleased_; }
    [[nodiscard]] bool isGamepadButtonDown(SDL_GamepadButton button) const noexcept;
    [[nodiscard]] bool wasGamepadButtonPressed(SDL_GamepadButton button) const noexcept;
    [[nodiscard]] bool wasGamepadButtonReleased(SDL_GamepadButton button) const noexcept;
    [[nodiscard]] float gamepadAxis(SDL_GamepadAxis axis) const noexcept;

private:
    using KeyStates = std::array<bool, SDL_SCANCODE_COUNT>;
    using GamepadButtons = std::array<bool, SDL_GAMEPAD_BUTTON_COUNT>;
    using GamepadAxes = std::array<float, SDL_GAMEPAD_AXIS_COUNT>;

    KeyStates down_{};
    KeyStates pressed_{};
    KeyStates released_{};
    GamepadButtons gamepadButtons_{};
    GamepadButtons gamepadPressed_{};
    GamepadButtons gamepadReleased_{};
    GamepadAxes gamepadAxes_{};
    Vec2 pointerPosition_{};
    bool pointerDown_ = false;
    bool pointerPressed_ = false;
    bool pointerReleased_ = false;
};

} // namespace gb
