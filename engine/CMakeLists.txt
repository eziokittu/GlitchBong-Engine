add_library(GlitchBongEngine STATIC)
add_library(GlitchBong::Engine ALIAS GlitchBongEngine)

target_sources(
    GlitchBongEngine
    PRIVATE
        src/asset/AssetManager.cpp
        src/asset/AssetPath.cpp
        src/audio/AudioSystem.cpp
        src/core/Application.cpp
        src/input/Input.cpp
        src/render/Renderer.cpp
        src/render/Texture.cpp
        src/scene/SceneManager.cpp
        src/ui/Button.cpp
        src/ui/Font.cpp
        src/ui/TextLabel.cpp
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            include/glitchbong/Engine.hpp
            include/glitchbong/animation/Animation.hpp
            include/glitchbong/asset/AssetManager.hpp
            include/glitchbong/asset/AssetPath.hpp
            include/glitchbong/audio/AudioSystem.hpp
            include/glitchbong/core/Application.hpp
            include/glitchbong/core/EngineContext.hpp
            include/glitchbong/core/EntryPoint.hpp
            include/glitchbong/debug/Log.hpp
            include/glitchbong/input/Input.hpp
            include/glitchbong/math/Rect.hpp
            include/glitchbong/math/Vec2.hpp
            include/glitchbong/physics/Collision.hpp
            include/glitchbong/render/Camera2D.hpp
            include/glitchbong/render/Color.hpp
            include/glitchbong/render/Renderer.hpp
            include/glitchbong/render/Texture.hpp
            include/glitchbong/scene/Scene.hpp
            include/glitchbong/scene/SceneManager.hpp
            include/glitchbong/ui/Button.hpp
            include/glitchbong/ui/Font.hpp
            include/glitchbong/ui/TextLabel.hpp
)

target_link_libraries(
    GlitchBongEngine
    PUBLIC
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
        SDL3_ttf::SDL3_ttf
)
target_compile_features(GlitchBongEngine PUBLIC cxx_std_20)

include(../cmake/ProjectWarnings.cmake)
glitchbong_set_project_warnings(GlitchBongEngine)
