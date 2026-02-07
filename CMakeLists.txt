cmake_minimum_required(VERSION 3.15)
project(WolfSurvival)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2
find_package(SDL2 REQUIRED)

# ImGui directory
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/libs/imgui)

# Include directories
include_directories(
    ${SDL2_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/src
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# ImGui source files
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer2.cpp
)

# Game source files
set(GAME_SOURCES
    src/main.cpp
    src/Game.cpp
    src/DecisionTree.cpp
    src/EventSystem.cpp
    src/Inventory.cpp
    src/Pack.cpp
    src/ActionQueue.cpp
    src/SaveSystem.cpp
    src/ASCIIArt.cpp          
    src/AchievementSystem.cpp 
    src/SoundSystem.cpp           
)

# All sources combined
set(ALL_SOURCES ${GAME_SOURCES} ${IMGUI_SOURCES})

# Add executable
add_executable(WolfSurvival ${ALL_SOURCES})

# Link libraries (platform-specific)
if(UNIX AND NOT APPLE)
    # Linux
    target_link_libraries(WolfSurvival
        ${SDL2_LIBRARIES}
        stdc++fs  # For filesystem support in C++17
        dl        # Dynamic linking library
        pthread   # Threading support
    )
elseif(APPLE)
    # macOS
    target_link_libraries(WolfSurvival
        ${SDL2_LIBRARIES}
    )
elseif(WIN32)
    # Windows
    target_link_libraries(WolfSurvival
        ${SDL2_LIBRARIES}
    )
endif()

# Create saves directory on build
add_custom_command(TARGET WolfSurvival POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/saves
    COMMENT "Creating saves directory"
)

# Copy SDL2 DLL to build directory on Windows
if(WIN32)
    add_custom_command(TARGET WolfSurvival POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL2::SDL2>
        $<TARGET_FILE_DIR:WolfSurvival>
        COMMENT "Copying SDL2 DLL to build directory"
    )
endif()
