# Wolf Survival Adventure Game 🐺

A narrative-driven survival game where you play as a lone wolf navigating the wilderness, making crucial decisions, managing resources, and potentially building a pack.

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Dependencies](#dependencies)
- [Building the Game](#building-the-game)
- [Game Mechanics](#game-mechanics)
- [Code Architecture](#code-architecture)
- [Contributing](#contributing)

## 🎮 Overview

Wolf Survival Adventure is a text-based decision game with a graphical interface built using SDL2 and Dear ImGui. You play as a wolf separated from your pack during a storm. Your choices determine your survival, relationships, and ultimate fate in the wilderness.

## ✨ Features

### Core Gameplay
- **Dynamic Decision Tree**: 20+ story nodes with multiple branching paths
- **Resource Management**: Track health, hunger, energy, and reputation
- **Pack Mechanics**: Recruit and manage wolf pack members with different roles
- **Action Queue System**: Plan and execute multi-turn actions (hunting, traveling, scouting)
- **Inventory System**: Collect and use items (food, herbs, tools, maps)
- **Event System**: Random and scripted events affect your journey

### Game Systems
- **Achievement System**: 15 unlockable achievements tracking various accomplishments
- **Save/Load System**: 5 manual save slots + autosave functionality
- **Sound System**: ASCII-based audio cues and ambient sounds
- **ASCII Art**: Rich visual storytelling through ASCII graphics

### Multiple Endings
- **Alpha Wolf**: Lead a powerful pack
- **Lone Wanderer**: Survive alone with freedom
- **Tragic Death**: The wilderness proves too harsh
- **Pack Reunion**: Find your original pack
- **Heroic Sacrifice**: Save others at great cost

## 📁 Project Structure

```
wolf-game/
├── src/
│   ├── main.cpp                 # Entry point
│   ├── Game.cpp/h               # Main game controller
│   ├── Types.h                  # Core data types and structures
│   │
│   ├── DecisionTree.cpp/h       # Story and decision management
│   ├── EventSystem.cpp/h        # Random event generation
│   ├── ActionQueue.cpp/h        # Multi-turn action system
│   │
│   ├── Inventory.cpp/h          # Item management (linked list)
│   ├── Pack.cpp/h               # Wolf pack management (linked list)
│   │
│   ├── AchievementSystem.cpp/h  # Achievement tracking
│   ├── SaveSystem.cpp/h         # Save/load functionality
│   ├── SoundSystem.cpp/h        # Audio feedback
│   ├── ASCIIArt.cpp/h          # Visual ASCII art
│   └── GameState.h              # State management structures
│
├── libs/
│   └── imgui/                   # Dear ImGui library (not included)
│
├── saves/                       # Generated save files
├── CMakeLists.txt              # Build configuration
└── README.md                   # This file
```

## 🔧 Dependencies

### Required
- **C++17** compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **CMake 3.10+**
- **SDL2** - Simple DirectMedia Layer for window/input
- **Dear ImGui** - Immediate mode GUI library

### Installing Dependencies

#### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install build-essential cmake libsdl2-dev
```

#### macOS (Homebrew)
```bash
brew install cmake sdl2
```

#### Windows
- Install [CMake](https://cmake.org/download/)
- Install [SDL2](https://www.libsdl.org/download-2.0.php)
- Or use [vcpkg](https://github.com/microsoft/vcpkg):
```bash
vcpkg install sdl2
```

### Setting up ImGui
```bash
cd libs
git clone https://github.com/ocornut/imgui.git
```

## 🔨 Building the Game

### Linux/macOS
```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
make

# Run
./wolf_game
```

### Windows (Visual Studio)
```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
./Release/wolf_game.exe
```

## 🎯 Game Mechanics

### Stats System
- **Health (0-100)**: Life force. Reaches 0 = death
- **Hunger (0-100)**: Satiation level. High = starving
- **Energy (0-100)**: Action capacity. Low = exhausted
- **Reputation (0-100)**: Standing with other wolves

### Pack Roles
- **Alpha**: Leader (+leadership bonus)
- **Hunter**: Specialized in hunting (+hunt success)
- **Scout**: Exploration specialist (+discovery chance)
- **Guard**: Protector (+defense bonus)
- **Omega**: Subordinate (flexible role)

### Item Types
- **Food**: Reduces hunger
- **Herbs**: Restores health
- **Tools**: Improves success rates
- **Maps**: Reveals new locations
- **Special**: Unique story items

### Actions
- **Hunt**: Multi-turn action to catch prey (4 turns)
- **Travel**: Move to new locations (3 turns)
- **Scout**: Explore and mark territory (3 turns)
- **Rest**: Recover energy (variable duration)

## 🏗️ Code Architecture

### Design Patterns
- **Linked Lists**: Custom implementations for Inventory and Pack management
- **Priority Queue**: Event system with urgency-based processing
- **State Pattern**: Game screen management (Menu → Playing → Game Over)
- **Factory Pattern**: Action creation methods
- **Command Pattern**: Undo/redo functionality with state history

### Key Classes

#### Game
Main controller managing all subsystems and game flow.
```cpp
class Game {
    DecisionTree decisionTree;
    EventSystem eventSystem;
    Inventory inventory;
    WolfPack wolfPack;
    ActionQueue actionQueue;
    // ... more systems
};
```

#### DecisionTree
Binary tree structure for story progression.
```cpp
struct DecisionNode {
    int id;
    std::string scenario;
    std::vector<Choice> choices;
    DecisionNode *left, *right;
};
```

#### Inventory (Linked List)
```cpp
struct InventoryItem {
    std::string name;
    ItemType type;
    int effectValue;
    InventoryItem* next;
};
```

#### WolfPack (Linked List)
```cpp
struct PackMember {
    std::string name;
    WolfRole role;
    int loyalty, strength, huntingSkill;
    PackMember* next;
};
```

### Memory Management
- **RAII**: Resource management through constructors/destructors
- **Smart Pointers**: `unique_ptr` for action queue
- **Manual Management**: Linked lists with proper cleanup in destructors
- **Copy Semantics**: Proper copy constructors and assignment operators

## 🎨 UI Features

### ImGui Windows
- **Main Game Screen**: Story text, choices, and status
- **Inventory Window**: Item management
- **Pack Window**: View and manage pack members
- **Action Queue**: See queued actions and progress
- **Statistics**: Detailed stat breakdown
- **Achievements**: Track unlocked achievements
- **Save/Load**: Manage save games

### ASCII Art Integration
- Dynamic wolf expressions based on mood
- Scene illustrations for different locations
- Weather effects visualization
- Ending celebration art

## 📝 Save File Format

Saves are stored in binary format (`.wgs` files) containing:
- Save metadata (name, timestamp, day)
- Current node ID for story position
- Complete wolf stats
- Serialized inventory items
- Pack member data
- Event log history

## 🏆 Achievements

### Survival
- Week Survivor (7 days)
- Month Survivor (30 days)
- Survivalist (survive 3 days below 20 health)

### Pack
- Pack Leader (form pack of 5 wolves)
- Alpha Wolf ending

### Skills
- Hunter Master (10 successful hunts)
- Explorer (visit 15 locations)
- Collector (collect 20 items)

### Story
- Speedrunner (ending in under 15 days)
- Story Master (10 different story nodes)
- Completionist (unlock all 5 endings)

## 🐛 Known Issues

- ImGui library must be manually downloaded
- SDL2 paths may need adjustment for different systems
- Sound system uses basic console beeps (platform-dependent)

## 🔮 Future Enhancements

- [ ] Graphical assets to replace ASCII art
- [ ] True audio system with sound files
- [ ] More story nodes and endings
- [ ] Multiplayer pack coordination
- [ ] Seasons and weather system
- [ ] Territory control mechanics
- [ ] Breeding and pup management

## 📄 License

This project is provided as-is for educational purposes.

## 🤝 Contributing

This is an educational project demonstrating:
- C++ OOP principles
- Data structures (linked lists, trees, queues)
- Game architecture patterns
- CMake build systems
- GUI integration with ImGui

Feel free to fork and extend!

## 📧 Support

For questions about the code structure or game mechanics, please refer to inline code comments or create an issue.

---

**Made with ❤️ and C++17**

*May your howls echo through the wilderness!* 🐺🌲
