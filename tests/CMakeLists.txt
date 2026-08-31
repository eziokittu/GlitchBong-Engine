add_executable(GlitchBongEngineTests CollisionTests.cpp)
target_link_libraries(GlitchBongEngineTests PRIVATE GlitchBong::Engine)

include(../cmake/ProjectWarnings.cmake)
glitchbong_set_project_warnings(GlitchBongEngineTests)

add_test(NAME engine-collision-tests COMMAND GlitchBongEngineTests)

