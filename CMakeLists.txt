cmake_minimum_required(VERSION 3.20)
project(sokoban CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

add_executable(sokoban
    src/main.cpp
    src/level.cpp
    src/game.cpp
    src/graphics.cpp
    src/audio.cpp
)

target_include_directories(sokoban PRIVATE include)

target_link_libraries(sokoban PRIVATE raylib)

target_compile_definitions(sokoban PRIVATE
    LEVELS_DIR="${CMAKE_SOURCE_DIR}/levels"
    ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)