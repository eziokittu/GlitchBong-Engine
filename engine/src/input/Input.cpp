#include "glitchbong/input/Input.hpp"

#include <SDL3/SDL_events.h>

#include <algorithm>
#include <cstddef>

namespace gb {
namespace {

[[nodiscard]] constexpr std::size_t indexOf(const SDL_Scancode key) noexcept {
    return static_cast<std::size_t>(key);
}

} // namespace

void Input::processEvent(const SDL_Event& event) noexcept {
    if (event.type == SDL_EVENT_KEY_DOWN) {
        const auto index = indexOf(event.key.scancode);
        if (!event.key.repeat && index < down_.size()) {
            pressed_[index] = true;
        }
        if (index < down_.size()) {
            down_[index] = true;
        }
    } else if (event.type == SDL_EVENT_KEY_UP) {
        const auto index = indexOf(event.key.scancode);
        if (index < down_.size()) {
            down_[index] = false;
            released_[index] = true;
        }
    } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        down_.fill(false);
        gamepadButtons_.fill(false);
        pointerDown_ = false;
    } else if (event.type == SDL_EVENT_MOUSE_MOTION) {
        pointerPosition_ = {event.motion.x, event.motion.y};
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
               event.button.button == SDL_BUTTON_LEFT) {
        pointerPosition_ = {event.button.x, event.button.y};
        pointerDown_ = true;
        pointerPressed_ = true;
    } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP &&
               event.button.button == SDL_BUTTON_LEFT) {
        pointerPosition_ = {event.button.x, event.button.y};
        pointerDown_ = false;
        pointerReleased_ = true;
    } else if (event.type == SDL_EVENT_FINGER_DOWN) {
        pointerPosition_ = {event.tfinger.x, event.tfinger.y};
        pointerDown_ = true;
        pointerPressed_ = true;
    } else if (event.type == SDL_EVENT_FINGER_MOTION) {
        pointerPosition_ = {event.tfinger.x, event.tfinger.y};
    } else if (event.type == SDL_EVENT_FINGER_UP) {
        pointerPosition_ = {event.tfinger.x, event.tfinger.y};
        pointerDown_ = false;
        pointerReleased_ = true;
    } else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        const auto index = static_cast<std::size_t>(event.gbutton.button);
        if (index < gamepadButtons_.size()) {
            if (!gamepadButtons_[index]) {
                gamepadPressed_[index] = true;
            }
            gamepadButtons_[index] = true;
        }
    } else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
        const auto index = static_cast<std::size_t>(event.gbutton.button);
        if (index < gamepadButtons_.size()) {
            gamepadButtons_[index] = false;
            gamepadReleased_[index] = true;
        }
    } else if (event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION) {
        const auto index = static_cast<std::size_t>(event.gaxis.axis);
        if (index < gamepadAxes_.size()) {
            constexpr float axisMaximum = 32'767.0F;
            gamepadAxes_[index] = std::clamp(
                static_cast<float>(event.gaxis.value) / axisMaximum, -1.0F, 1.0F);
        }
    }
}

void Input::consumeTransitions() noexcept {
    pressed_.fill(false);
    released_.fill(false);
    gamepadPressed_.fill(false);
    gamepadReleased_.fill(false);
    pointerPressed_ = false;
    pointerReleased_ = false;
}

bool Input::isDown(const SDL_Scancode key) const noexcept {
    const auto index = indexOf(key);
    return index < down_.size() && down_[index];
}

bool Input::wasPressed(const SDL_Scancode key) const noexcept {
    const auto index = indexOf(key);
    return index < pressed_.size() && pressed_[index];
}

bool Input::wasReleased(const SDL_Scancode key) const noexcept {
    const auto index = indexOf(key);
    return index < released_.size() && released_[index];
}

bool Input::isGamepadButtonDown(const SDL_GamepadButton button) const noexcept {
    const auto index = static_cast<std::size_t>(button);
    return index < gamepadButtons_.size() && gamepadButtons_[index];
}

bool Input::wasGamepadButtonPressed(const SDL_GamepadButton button) const noexcept {
    const auto index = static_cast<std::size_t>(button);
    return index < gamepadPressed_.size() && gamepadPressed_[index];
}

bool Input::wasGamepadButtonReleased(const SDL_GamepadButton button) const noexcept {
    const auto index = static_cast<std::size_t>(button);
    return index < gamepadReleased_.size() && gamepadReleased_[index];
}

float Input::gamepadAxis(const SDL_GamepadAxis axis) const noexcept {
    const auto index = static_cast<std::size_t>(axis);
    return index < gamepadAxes_.size() ? gamepadAxes_[index] : 0.0F;
}

} // namespace gb
