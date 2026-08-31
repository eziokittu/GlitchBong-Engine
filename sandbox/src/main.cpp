#define SDL_MAIN_USE_CALLBACKS 1

#include "SandboxScene.hpp"

#include <glitchbong/Engine.hpp>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <memory>

gb::GameBootstrap gb::createGame() {
    return {
        .config = {.title = "GlitchBong Engine Sandbox",
                   .logicalWidth = 960,
                   .logicalHeight = 540,
                   .fixedUpdateRate = 120.0F,
                   .audioTracks = 24},
        .initialScene = std::make_unique<SandboxScene>(),
    };
}

SDL_AppResult SDL_AppInit(void** appState, int, char**) {
    auto application = std::make_unique<gb::Application>();
    auto game = gb::createGame();
    if (!application->initialize(game.config, std::move(game.initialScene))) {
        return SDL_APP_FAILURE;
    }

    *appState = application.release();
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appState, SDL_Event* event) {
    return static_cast<gb::Application*>(appState)->handleEvent(*event);
}

SDL_AppResult SDL_AppIterate(void* appState) {
    return static_cast<gb::Application*>(appState)->iterate();
}

void SDL_AppQuit(void* appState, SDL_AppResult) {
    delete static_cast<gb::Application*>(appState);
}
