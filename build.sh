#!/bin/bash
echo "Building Wolf Survival Game..."

g++ -std=c++17 \
    -I./libs/imgui \
    -I./libs/imgui/backends \
    -I/usr/include/SDL2 \
    -I./src \
    libs/imgui/imgui.cpp \
    libs/imgui/imgui_draw.cpp \
    libs/imgui/imgui_widgets.cpp \
    libs/imgui/imgui_demo.cpp \
    libs/imgui/backends/imgui_impl_sdl2.cpp \
    libs/imgui/backends/imgui_impl_sdlrenderer2.cpp \
    src/main.cpp \
    src/Game.cpp \
    src/DecisionTree.cpp \
    src/EventSystem.cpp \
    src/Inventory.cpp \
    -lSDL2 -lSDL2_image -lpthread -o WolfSurvival

if [ $? -eq 0 ]; then
    echo "✅ Build successful!"
    echo "🎮 Run with: ./WolfSurvival"
else
    echo "❌ Build failed!"
fi
