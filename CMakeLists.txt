cmake_minimum_required(VERSION 3.16)
project(cpp_game_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# ---- Engine library ----
add_library(engine STATIC
    src/engine/Engine.cpp
    src/engine/Window.cpp
    src/engine/Renderer.cpp
    src/engine/Input.cpp
    src/engine/Audio.cpp
    src/engine/Entity.cpp
    src/engine/Scene.cpp
    src/engine/Physics.cpp
    src/engine/Utils/Logger.cpp
    src/engine/Utils/Timer.cpp
)

target_include_directories(engine PUBLIC include)

target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic)

# ---- Main game executable ----
add_executable(game_engine src/main.cpp)
target_link_libraries(game_engine PRIVATE engine)

# ---- Example ----
add_executable(hello_window examples/hello_window.cpp)
target_link_libraries(hello_window PRIVATE engine)

# ---- Tests (optional) ----
enable_testing()
add_executable(engine_tests tests/test_main.cpp)
target_link_libraries(engine_tests PRIVATE engine)
add_test(NAME engine_tests COMMAND engine_tests)
