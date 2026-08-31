set(SANDBOX_SOURCES
    src/main.cpp
    src/SandboxScene.cpp
    src/SandboxScene.hpp
)

if(ANDROID)
    add_library(main SHARED ${SANDBOX_SOURCES})
    set(SANDBOX_TARGET main)
else()
    add_executable(GlitchBongSandbox ${SANDBOX_SOURCES})
    set(SANDBOX_TARGET GlitchBongSandbox)
endif()

target_link_libraries(${SANDBOX_TARGET} PRIVATE GlitchBong::Engine)
target_include_directories(${SANDBOX_TARGET} PRIVATE src)

if(MINGW)
    target_link_options(${SANDBOX_TARGET} PRIVATE -mwindows)
endif()

if(EMSCRIPTEN)
    set_target_properties(${SANDBOX_TARGET} PROPERTIES SUFFIX ".html")
    target_link_options(
        ${SANDBOX_TARGET}
        PRIVATE
            "-sALLOW_MEMORY_GROWTH=1"
            "-sMIN_WEBGL_VERSION=2"
            "-sMAX_WEBGL_VERSION=2"
            "--preload-file=${PROJECT_SOURCE_DIR}/assets@/assets"
            "--shell-file=${PROJECT_SOURCE_DIR}/web/shell.html"
    )
elseif(NOT ANDROID)
    add_custom_command(
        TARGET ${SANDBOX_TARGET}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${PROJECT_SOURCE_DIR}/assets"
                "$<TARGET_FILE_DIR:${SANDBOX_TARGET}>/assets"
        COMMENT "Copying sandbox assets"
    )
endif()

include(../cmake/ProjectWarnings.cmake)
glitchbong_set_project_warnings(${SANDBOX_TARGET})
