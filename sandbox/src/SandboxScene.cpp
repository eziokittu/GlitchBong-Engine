#include "SandboxScene.hpp"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>

#include <algorithm>

void SandboxScene::onEnter(gb::EngineContext& context) {
    playerTexture_ = context.assets.loadTexture("sprites/runner.svg");
    font_ = context.assets.loadFont("fonts/PressStart2P-Regular.ttf", 12.0F);

    title_.setFont(font_);
    title_.setText("GLITCHBONG ENGINE - 2D SANDBOX");
    title_.setColor({98, 210, 162, 255});
    help_.setFont(font_);
    help_.setText("WASD / ARROWS / GAMEPAD / TOUCH   SPACE: SOUND");
    help_.setColor({210, 220, 232, 255});
    debugButton_.configure({{790.0F, 20.0F}, {145.0F, 42.0F}}, "DEBUG", font_);

    animator_.play(gb::AnimationClip{{
        {{{0.0F, 0.0F}, {32.0F, 32.0F}}, 0.12F},
        {{{32.0F, 0.0F}, {32.0F, 32.0F}}, 0.12F},
        {{{64.0F, 0.0F}, {32.0F, 32.0F}}, 0.12F},
        {{{96.0F, 0.0F}, {32.0F, 32.0F}}, 0.12F},
    }});
    static_cast<void>(context.audio.createTone("sandbox.blip", 660.0F, 0.09F));
}

void SandboxScene::handleEvent(gb::EngineContext& context, const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat &&
        event.key.scancode == SDL_SCANCODE_F3) {
        showDebug_ = !showDebug_;
        static_cast<void>(context.audio.play("sandbox.blip"));
    }
}

void SandboxScene::fixedUpdate(gb::EngineContext& context, const float fixedDeltaSeconds) {
    const gb::Input& input = context.input;
    gb::Vec2 direction{
        static_cast<float>(input.isDown(SDL_SCANCODE_D) || input.isDown(SDL_SCANCODE_RIGHT)) -
            static_cast<float>(input.isDown(SDL_SCANCODE_A) || input.isDown(SDL_SCANCODE_LEFT)),
        static_cast<float>(input.isDown(SDL_SCANCODE_S) || input.isDown(SDL_SCANCODE_DOWN)) -
            static_cast<float>(input.isDown(SDL_SCANCODE_W) || input.isDown(SDL_SCANCODE_UP)),
    };

    const gb::Vec2 gamepad{
        input.gamepadAxis(SDL_GAMEPAD_AXIS_LEFTX),
        input.gamepadAxis(SDL_GAMEPAD_AXIS_LEFTY),
    };
    if (gamepad.lengthSquared() > 0.04F) {
        direction = gamepad;
    }

    // A simple mobile fallback: hold anywhere outside the debug button to move
    // from screen center toward the pointer. A virtual-stick widget can later
    // build on the same normalized pointer input.
    if (input.isPointerDown() && !debugButton_.bounds().contains(input.pointerPosition())) {
        direction = gb::Vec2{input.pointerPosition().x - 480.0F,
                             input.pointerPosition().y - 270.0F}
                        .normalized();
    }

    if (direction.lengthSquared() > 1.0F) {
        direction = direction.normalized();
    }

    constexpr float playerSpeed = 240.0F;
    const gb::Vec2 movement = direction * (playerSpeed * fixedDeltaSeconds);
    gb::collision::moveAndSlide(player_, movement, walls_);

    moving_ = direction.lengthSquared() > 0.01F;
    if (moving_) {
        animator_.update(fixedDeltaSeconds);
    } else {
        animator_.reset();
    }

    if (input.wasPressed(SDL_SCANCODE_SPACE) ||
        input.wasGamepadButtonPressed(SDL_GAMEPAD_BUTTON_SOUTH)) {
        static_cast<void>(context.audio.play("sandbox.blip"));
    }
    if (debugButton_.update(input)) {
        showDebug_ = !showDebug_;
        static_cast<void>(context.audio.play("sandbox.blip"));
    }

    const gb::Vec2 desiredCamera{player_.center().x - 480.0F, player_.center().y - 270.0F};
    camera_.setPosition({
        std::clamp(desiredCamera.x, 0.0F, 240.0F),
        std::clamp(desiredCamera.y, 0.0F, 180.0F),
    });
}

void SandboxScene::render(gb::EngineContext& context, float) {
    gb::Renderer& renderer = context.renderer;
    for (const auto& wall : walls_) {
        const gb::Rect screenWall = camera_.worldToScreen(wall);
        renderer.fillRect(screenWall, gb::colors::obstacle);
        if (showDebug_) {
            renderer.drawRect(screenWall, gb::colors::debug);
        }
    }

    const gb::Rect screenPlayer = camera_.worldToScreen(player_);
    if (playerTexture_ && playerTexture_->valid()) {
        const gb::AnimationFrame* frame = animator_.currentFrame();
        renderer.drawTexture(*playerTexture_, screenPlayer, frame != nullptr ? &frame->source : nullptr);
    } else {
        renderer.fillRect(screenPlayer, gb::colors::player);
    }
    if (showDebug_) {
        renderer.drawRect(screenPlayer, gb::colors::debug);
    }

    renderer.fillRect({{0.0F, 0.0F}, {960.0F, 78.0F}}, {13, 17, 23, 235});
    title_.draw(renderer, {20.0F, 16.0F});
    help_.draw(renderer, {20.0F, 49.0F});
    debugButton_.draw(renderer);
}
