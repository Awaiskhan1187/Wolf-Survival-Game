cmake_minimum_required(VERSION 3.10)
project(WolfGame)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL2 REQUIRED)

include_directories(
    ${SDL2_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/libs/imgui
    ${CMAKE_SOURCE_DIR}/libs/imgui/backends
    ${CMAKE_SOURCE_DIR}/src
)

file(GLOB GAME_SOURCES
    "src/*.cpp"
)

file(GLOB IMGUI_SOURCES
    "libs/imgui/*.cpp"
    "libs/imgui/backends/imgui_impl_sdl2.cpp"
    "libs/imgui/backends/imgui_impl_sdlrenderer2.cpp"
)

add_executable(wolf_game
    ${GAME_SOURCES}
    ${IMGUI_SOURCES}
)

target_link_libraries(wolf_game ${SDL2_LIBRARIES})
