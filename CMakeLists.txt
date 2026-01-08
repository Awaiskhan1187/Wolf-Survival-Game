cmake_minimum_required(VERSION 3.15)
project(WolfSurvival)

set(CMAKE_CXX_STANDARD 17)

# Find SDL2
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

# Include directories
include_directories(${SDL2_INCLUDE_DIRS}
                    ${SDL2_IMAGE_INCLUDE_DIRS}
                    ${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/DecisionTree.cpp
    src/EventSystem.cpp
    src/Inventory.cpp
)

# Add executable
add_executable(WolfSurvival ${SOURCES})

# Link libraries
target_link_libraries(WolfSurvival
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    imgui
    imgui_impl_sdl2
    imgui_impl_sdlrenderer2
)
