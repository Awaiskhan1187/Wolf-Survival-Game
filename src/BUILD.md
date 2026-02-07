# Build Instructions

## Quick Start

### Prerequisites Check
```bash
# Check C++ compiler
g++ --version  # or clang++ --version

# Check CMake
cmake --version

# Check SDL2
pkg-config --modversion sdl2  # Linux/Mac
```

### Step-by-Step Build Process

#### 1. Clone/Download the Project
```bash
cd /path/to/your/projects
# If you have the files, skip to step 2
```

#### 2. Setup ImGui Library
```bash
cd wolf-game
mkdir -p libs
cd libs

# Clone ImGui
git clone https://github.com/ocornut/imgui.git

# Verify ImGui files
ls imgui/  # Should see imgui.cpp, imgui.h, etc.
ls imgui/backends/  # Should see SDL2 backend files

cd ..
```

#### 3. Create Project Structure
```bash
# Create necessary directories
mkdir -p src saves

# Move all source files to src/
mv *.cpp *.h src/

# Keep CMakeLists.txt in root
# Keep README.md in root
```

Your directory structure should look like:
```
wolf-game/
├── CMakeLists.txt
├── README.md
├── BUILD.md (this file)
├── src/
│   ├── main.cpp
│   ├── Game.cpp
│   ├── Game.h
│   ├── ... (all other .cpp and .h files)
├── libs/
│   └── imgui/
│       ├── imgui.cpp
│       ├── imgui.h
│       ├── backends/
│       │   ├── imgui_impl_sdl2.cpp
│       │   └── imgui_impl_sdlrenderer2.cpp
│       └── ... (other imgui files)
└── saves/ (will be created at runtime)
```

#### 4. Update CMakeLists.txt Paths (if needed)
If you're using a different structure, edit `CMakeLists.txt`:
```cmake
# Update these paths to match your structure:
include_directories(
    ${SDL2_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/libs/imgui
    ${CMAKE_SOURCE_DIR}/libs/imgui/backends
    ${CMAKE_SOURCE_DIR}/src
)
```

#### 5. Build the Project

##### Linux/macOS:
```bash
# Create and enter build directory
mkdir build
cd build

# Generate build files
cmake ..

# If SDL2 not found, specify path:
cmake -DSDL2_INCLUDE_DIR=/usr/include/SDL2 \
      -DSDL2_LIBRARY=/usr/lib/x86_64-linux-gnu/libSDL2.so ..

# Build the project
make -j4  # Use 4 cores for faster build

# Run the game
./wolf_game
```

##### Windows with Visual Studio:
```bash
# Open Command Prompt in project root
mkdir build
cd build

# Generate Visual Studio solution
cmake -G "Visual Studio 16 2019" ..

# Build
cmake --build . --config Release

# Run
Release\wolf_game.exe
```

##### Windows with MinGW:
```bash
mkdir build
cd build

cmake -G "MinGW Makefiles" ..
mingw32-make

wolf_game.exe
```

## Troubleshooting

### SDL2 Not Found
**Linux:**
```bash
sudo apt-get install libsdl2-dev
```

**macOS:**
```bash
brew install sdl2
```

**Windows:**
1. Download SDL2 development libraries from https://www.libsdl.org/
2. Extract to `C:\SDL2` or specify path in CMake:
```bash
cmake -DSDL2_DIR=C:/SDL2/cmake ..
```

### ImGui Files Not Found
```bash
# Make sure ImGui is in the right place
ls libs/imgui/imgui.h  # Should exist
ls libs/imgui/backends/imgui_impl_sdl2.cpp  # Should exist
```

If missing:
```bash
cd libs
git clone https://github.com/ocornut/imgui.git
```

### Compiler Errors

**C++17 not supported:**
```bash
# Update CMakeLists.txt
set(CMAKE_CXX_STANDARD 14)  # Instead of 17
```

**Missing headers:**
- Ensure all .h files are in `src/` directory
- Check `#include` paths in .cpp files

### Linking Errors

**Undefined reference to SDL functions:**
```bash
# On Linux, might need additional libraries:
sudo apt-get install libsdl2-2.0-0

# Update CMakeLists.txt:
target_link_libraries(wolf_game ${SDL2_LIBRARIES} -lm -ldl -lpthread)
```

## Platform-Specific Notes

### Linux
- Uses system package manager for SDL2
- Standard GCC/Clang build process
- May require `libstdc++` or `libc++`

### macOS
- Homebrew recommended for dependencies
- XCode command line tools required
- May need to specify SDK path:
```bash
cmake -DCMAKE_OSX_SYSROOT=/Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk ..
```

### Windows
- Use either Visual Studio or MinGW
- SDL2 DLLs must be in executable directory or PATH
- ImGui works cross-platform, no special config needed

## Development Build

For debugging:
```bash
mkdir build-debug
cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
gdb ./wolf_game  # or lldb on macOS
```

## Clean Build

If you encounter issues:
```bash
# Remove build directory
rm -rf build

# Clean CMake cache
rm -rf CMakeFiles CMakeCache.txt

# Rebuild from scratch
mkdir build
cd build
cmake ..
make
```

## Optimization Flags

For production build with optimizations:
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

This adds `-O3` optimization flags and strips debug symbols.

## IDE Support

### Visual Studio Code
1. Install C/C++ extension
2. Install CMake Tools extension
3. Open project folder
4. Use CMake: Configure command
5. Use CMake: Build command

### CLion
1. Open CMakeLists.txt as project
2. CLion automatically configures CMake
3. Use Build → Build Project

### Visual Studio
1. Open folder as CMake project
2. Or open generated .sln file from build directory

## Verification

After successful build, verify:
```bash
# Check executable exists
ls -lh wolf_game  # or wolf_game.exe on Windows

# Check it runs
./wolf_game

# You should see the game window with main menu
```

## Performance Tips

1. **Use Release build** for better performance
2. **Enable compiler optimizations** in CMakeLists.txt:
```cmake
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native")
```
3. **Multi-threaded build**: `make -j$(nproc)`

## Next Steps

After successful build:
1. Read [README.md](README.md) for game mechanics
2. Check out [GAMEPLAY.md](GAMEPLAY.md) for controls
3. Start playing and enjoy! 🐺

---

Need more help? Check the troubleshooting section or the inline code comments.
