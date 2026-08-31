#include "glitchbong/asset/AssetPath.hpp"

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_platform_defines.h>

#include <algorithm>

namespace gb {

std::string AssetPath::resolve(const std::string_view relativePath) {
    std::string clean{relativePath};
    std::replace(clean.begin(), clean.end(), '\\', '/');
    while (!clean.empty() && clean.front() == '/') {
        clean.erase(clean.begin());
    }

#if defined(SDL_PLATFORM_ANDROID)
    return clean;
#elif defined(SDL_PLATFORM_EMSCRIPTEN)
    return "/assets/" + clean;
#else
    const char* basePath = SDL_GetBasePath();
    return std::string{basePath != nullptr ? basePath : "./"} + "assets/" + clean;
#endif
}

} // namespace gb

