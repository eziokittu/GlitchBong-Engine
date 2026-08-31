#include <glitchbong/animation/Animation.hpp>
#include <glitchbong/input/Input.hpp>
#include <glitchbong/physics/Collision.hpp>
#include <glitchbong/render/Camera2D.hpp>

#include <SDL3/SDL_events.h>

#include <array>
#include <iostream>

namespace {

int failures = 0;

void expect(const bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        ++failures;
    }
}

} // namespace

int main() {
    constexpr gb::Rect origin{{0.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect overlapping{{5.0F, 5.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect touching{{10.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect separated{{20.0F, 20.0F}, {5.0F, 5.0F}};

    expect(gb::collision::overlaps(origin, overlapping), "overlapping rectangles collide");
    expect(!gb::collision::overlaps(origin, touching), "touching edges are not penetration");
    expect(!gb::collision::overlaps(origin, separated), "separated rectangles do not collide");

    gb::Rect moving{{0.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect wall{{15.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr std::array walls{wall};
    gb::collision::moveAndSlide(moving, {8.0F, 0.0F}, walls);
    expect(moving.position.x == 5.0F, "horizontal collision stops at the wall");

    gb::Animator animator;
    animator.play(gb::AnimationClip{{
        {{{0.0F, 0.0F}, {16.0F, 16.0F}}, 0.1F},
        {{{16.0F, 0.0F}, {16.0F, 16.0F}}, 0.1F},
    }});
    animator.update(0.11F);
    expect(animator.frameIndex() == 1, "animation advances after a frame duration");
    animator.update(0.1F);
    expect(animator.frameIndex() == 0, "looping animation returns to its first frame");

    gb::Animator zeroDurationAnimator;
    zeroDurationAnimator.play(gb::AnimationClip{{
        {{{0.0F, 0.0F}, {16.0F, 16.0F}}, 0.0F},
        {{{16.0F, 0.0F}, {16.0F, 16.0F}}, 0.1F},
    }});
    zeroDurationAnimator.update(0.01F);
    expect(zeroDurationAnimator.frameIndex() == 1,
           "zero-duration animation frames are clamped safely");

    gb::Camera2D camera;
    camera.setPosition({100.0F, 50.0F});
    camera.setZoom(2.0F);
    const gb::Vec2 screen = camera.worldToScreen(gb::Vec2{120.0F, 60.0F});
    expect(screen.x == 40.0F && screen.y == 20.0F,
           "camera translates and scales world coordinates");

    expect(origin.contains({5.0F, 5.0F}), "rectangle contains an interior point");
    expect(!origin.contains({11.0F, 5.0F}), "rectangle rejects an exterior point");

    gb::Input input;
    SDL_Event event{};
    event.type = SDL_EVENT_KEY_DOWN;
    event.key.scancode = SDL_SCANCODE_SPACE;
    event.key.repeat = false;
    input.processEvent(event);
    expect(input.isDown(SDL_SCANCODE_SPACE), "key-down state is recorded");
    expect(input.wasPressed(SDL_SCANCODE_SPACE), "key transition is recorded once");
    input.consumeTransitions();
    expect(input.isDown(SDL_SCANCODE_SPACE), "consuming transitions preserves held keys");
    expect(!input.wasPressed(SDL_SCANCODE_SPACE), "pressed transition is consumed");

    event = {};
    event.type = SDL_EVENT_KEY_UP;
    event.key.scancode = SDL_SCANCODE_SPACE;
    input.processEvent(event);
    expect(!input.isDown(SDL_SCANCODE_SPACE), "key-up clears held state");
    expect(input.wasReleased(SDL_SCANCODE_SPACE), "key release transition is recorded");

    event = {};
    event.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    event.gbutton.button = SDL_GAMEPAD_BUTTON_SOUTH;
    input.processEvent(event);
    expect(input.isGamepadButtonDown(SDL_GAMEPAD_BUTTON_SOUTH),
           "gamepad held state is recorded");
    expect(input.wasGamepadButtonPressed(SDL_GAMEPAD_BUTTON_SOUTH),
           "gamepad press transition is recorded");
    input.consumeTransitions();
    expect(!input.wasGamepadButtonPressed(SDL_GAMEPAD_BUTTON_SOUTH),
           "gamepad press transition is consumed");

    event = {};
    event.type = SDL_EVENT_MOUSE_BUTTON_UP;
    event.button.button = SDL_BUTTON_LEFT;
    event.button.x = 42.0F;
    event.button.y = 24.0F;
    input.processEvent(event);
    expect(input.wasPointerReleased(), "pointer release transition is recorded");
    expect(input.pointerPosition().x == 42.0F && input.pointerPosition().y == 24.0F,
           "pointer position follows button events");

    if (failures == 0) {
        std::cout << "All engine tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
