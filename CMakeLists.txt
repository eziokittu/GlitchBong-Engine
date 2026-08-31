cmake_minimum_required(VERSION 3.25)

project(
    GlitchBongEngine
    VERSION 0.2.0
    DESCRIPTION "A minimal, reusable C++ engine for 2D games"
    LANGUAGES C CXX
)

option(GLITCHBONG_BUILD_SANDBOX "Build the playable engine sandbox" ON)
option(GLITCHBONG_BUILD_TESTS "Build engine tests" ON)
option(GLITCHBONG_WARNINGS_AS_ERRORS "Treat project warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(cmake/Dependencies.cmake)
add_subdirectory(engine)

if(GLITCHBONG_BUILD_SANDBOX)
    add_subdirectory(sandbox)
endif()

if(GLITCHBONG_BUILD_TESTS AND NOT ANDROID AND NOT EMSCRIPTEN)
    include(CTest)
    add_subdirectory(tests)
endif()
