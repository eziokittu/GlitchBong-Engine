#pragma once

#include <SDL3/SDL_log.h>

#include <format>
#include <utility>

namespace gb::log {

template <typename... Args>
void info(const std::format_string<Args...> format, Args&&... args) {
    const auto message = std::format(format, std::forward<Args>(args)...);
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "%s", message.c_str());
}

template <typename... Args>
void warn(const std::format_string<Args...> format, Args&&... args) {
    const auto message = std::format(format, std::forward<Args>(args)...);
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s", message.c_str());
}

template <typename... Args>
void error(const std::format_string<Args...> format, Args&&... args) {
    const auto message = std::format(format, std::forward<Args>(args)...);
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", message.c_str());
}

} // namespace gb::log
