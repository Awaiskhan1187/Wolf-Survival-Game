# Code Architecture Documentation

## 🏗️ System Overview

The Wolf Survival Game uses a modular architecture with clear separation of concerns. Each subsystem is encapsulated in its own class with well-defined interfaces.

## 📋 Core Systems

### 1. Types.h - Foundation

**Purpose**: Defines core data structures used throughout the game.

```cpp
enum StatType {
    STAT_HEALTH, STAT_HUNGER, STAT_ENERGY, STAT_REPUTATION
};

struct StatEffect {
    StatType stat;
    int value;
};

struct WolfStats {
    int health, hunger, energy, reputation;
    
    void applyEffect(const StatEffect& effect);
    void applyEffects(const std::vector<StatEffect>& effects);
    bool isDead() const;
    bool isStarving() const;
    bool isHealthy() const;
};
```

**Design Notes**:
- Centralized stat management
- Value constraints (0-100) enforced in applyEffect
- Helper methods for state checking
- Used by all systems that affect player stats

---

### 2. Game Class - Main Controller

**File**: `Game.cpp/h`

**Responsibilities**:
- Initialize all subsystems
- Manage game loop and state
- Handle user input
- Coordinate between systems
- Render UI

**Key Components**:

```cpp
class Game {
private:
    // Core systems
    DecisionTree decisionTree;
    EventSystem eventSystem;
    Inventory inventory;
    WolfPack wolfPack;
    ActionQueue actionQueue;
    SaveSystem saveSystem;
    ASCIIArt asciiArt;
    AchievementSystem achievementSystem;
    SoundSystem soundSystem;
    
    // Game state
    WolfStats wolfStats;
    DecisionNode* currentNode;
    std::vector<std::string> eventLog;
    GameScreen currentScreen;
    
public:
    void initialize();
    void update();
    void render();
    void makeChoice(int choiceIndex);
};
```

**Game Flow**:
1. Initialize all systems
2. Build decision tree
3. Start at root node
4. Loop:
   - Render current state
   - Get user input
   - Process choice
   - Apply effects
   - Update systems
   - Check win/lose conditions

---

### 3. DecisionTree - Story System

**File**: `DecisionTree.cpp/h`

**Purpose**: Binary tree structure managing story progression.

**Node Structure**:
```cpp
struct DecisionNode {
    int id;
    std::string scenario;
    std::vector<Choice> choices;
    bool isEnding;
    std::string endingText;
    DecisionNode *left, *right;
};

struct Choice {
    std::string text;
    std::string description;
    int energyCost;
    std::vector<StatEffect> effects;
    int nextNodeId;
};
```

**Key Methods**:
```cpp
bool buildTree();                                        // Constructs story tree
DecisionNode* getNodeById(int id);                      // Navigate tree
std::vector<Choice> getAvailableChoices(node, stats);   // Filter choices
DecisionNode* makeChoice(fromNode, choice);             // Progress story
```

**Design Pattern**: Binary Tree
- Each node has up to 2 children (left/right)
- Nodes also have IDs for non-linear navigation
- Endings are leaf nodes with isEnding=true

**Story Structure**:
```
                 [1: Wake up]
                /            \
         [2: Hunt]        [3: Wait]
          /    \            /    \
    [4: Risk] [5: Safe] [6: Meet] [7: Hide]
        |        |         |         |
       ...      ...       ...       ...
```

---

### 4. Inventory System - Linked List

**File**: `Inventory.cpp/h`

**Purpose**: Manage items using singly linked list.

**Structure**:
```cpp
struct InventoryItem {
    std::string name;
    ItemType type;  // FOOD, HERB, TOOL, MAP, SPECIAL
    int effectValue;
    int quantity;
    InventoryItem* next;  // Linked list pointer
};

class Inventory {
private:
    InventoryItem* head;
    int itemCount;
    const int MAX_ITEMS = 10;
    
    InventoryItem* findItem(const std::string& name);
};
```

**Key Operations**:
```cpp
bool addItem(const InventoryItem& item);       // O(n) - check exists, add
bool useItem(const std::string& name, int& effect);  // O(n) - find, use
bool removeItem(const std::string& name);      // O(n) - find, remove
bool hasItem(const std::string& name);         // O(n) - search
```

**Memory Management**:
- Deep copy in copy constructor
- Proper cleanup in destructor
- Assignment operator overloaded

**Linked List Visualization**:
```
head -> [Rabbit Meat] -> [Healing Herb] -> [Map] -> nullptr
           qty: 2           qty: 1         qty: 1
```

---

### 5. WolfPack System - Linked List

**File**: `Pack.cpp/h`

**Purpose**: Manage wolf pack members using singly linked list.

**Structure**:
```cpp
struct PackMember {
    std::string name;
    WolfRole role;  // ALPHA, HUNTER, SCOUT, GUARD, OMEGA
    int loyalty;    // 0-100
    int strength;
    int huntingSkill;
    PackMember* next;
};

class WolfPack {
private:
    PackMember* head;
    int packSize;
    const int MAX_PACK_SIZE = 10;
    
    PackMember* findMember(const std::string& name);
};
```

**Key Operations**:
```cpp
bool addMember(name, role, strength, huntingSkill);  // O(1) - add to front
bool removeMember(const std::string& name);          // O(n) - find, remove
PackMember* getMember(const std::string& name);      // O(n) - search
int getHuntingBonus() const;                         // O(n) - calculate
void updateAllLoyalty(int change);                   // O(n) - iterate
```

**Pack Bonuses**:
```cpp
// Hunting bonus calculation
int bonus = 0;
for each hunter:
    bonus += huntingSkill / 10;
return min(40, bonus);  // Capped at +40%
```

**Linked List Visualization**:
```
head -> [Alpha: You] -> [Hunter: Shadow] -> [Scout: Swift] -> nullptr
           loyalty: 80      loyalty: 65        loyalty: 70
```

---

### 6. ActionQueue - Queue System

**File**: `ActionQueue.cpp/h`

**Purpose**: Manage multi-turn actions using STL queue.

**Structure**:
```cpp
struct GameAction {
    ActionType type;  // HUNT, TRAVEL, SCOUT, REST
    std::string description;
    int duration;     // Turns remaining
    int progress;     // 0-100%
    std::vector<std::string> stages;
    
    void advance();   // Decrement duration, update progress
    bool isComplete();
    std::string getCurrentStage();
};

class ActionQueue {
private:
    std::queue<GameAction> actionQueue;
    std::unique_ptr<GameAction> currentAction;
    const int MAX_QUEUE_SIZE = 5;
};
```

**Processing Flow**:
```cpp
void processTurn() {
    if (!hasCurrentAction() && !actionQueue.empty()) {
        currentAction = std::make_unique<GameAction>(actionQueue.front());
        actionQueue.pop();
    }
    
    if (currentAction) {
        currentAction->advance();
        if (currentAction->isComplete()) {
            // Action finished, reward player
            currentAction.reset();
            // Move to next action
        }
    }
}
```

**Queue Visualization**:
```
Current: [Hunt - Turn 2/4]
         ├─ Progress: 50%
         └─ Stage: "Closing in..."

Queued:  [Travel] -> [Scout] -> [Rest]
```

---

### 7. EventSystem - Priority Queue

**File**: `EventSystem.cpp/h`

**Purpose**: Generate and manage random events with priority.

**Structure**:
```cpp
struct GameEvent {
    std::string name;
    std::string description;
    int priority;  // 1=Critical, 2=Urgent, 3=Normal
    std::vector<StatEffect> effects;
    int probability;  // 0-100
    
    bool operator>(const GameEvent& other) const {
        return priority > other.priority;
    }
};

class EventSystem {
private:
    std::priority_queue<GameEvent, 
                       std::vector<GameEvent>, 
                       std::greater<GameEvent>> eventQueue;
    std::vector<GameEvent> allEvents;
};
```

**Event Selection**:
```cpp
GameEvent getRandomEvent() const {
    // Weighted random based on probability
    int totalWeight = sum of all probabilities;
    int random = rand() % totalWeight;
    int cumulative = 0;
    
    for (event in allEvents) {
        cumulative += event.probability;
        if (random < cumulative)
            return event;
    }
}
```

**Priority Processing**:
- Priority 1: Bear attacks, hunters - handle immediately
- Priority 2: Injuries, weather - handle next
- Priority 3: Discoveries, opportunities - handle when able

---

### 8. AchievementSystem

**File**: `AchievementSystem.cpp/h`

**Purpose**: Track and unlock player achievements.

**Structure**:
```cpp
enum AchievementID {
    ACH_SURVIVOR_7_DAYS,
    ACH_ALPHA_WOLF,
    ACH_PACK_LEADER,
    // ... more achievements
};

struct Achievement {
    AchievementID id;
    std::string name;
    std::string description;
    std::string icon;
    bool unlocked;
    std::time_t unlockTime;
    int progress;
    int target;
};

class AchievementSystem {
private:
    std::vector<Achievement> achievements;
    std::map<AchievementID, bool> unlockedMap;
    
    // Progress counters
    int wolvesRecruited;
    int huntCount;
    int itemsCollected;
    // ... more counters
};
```

**Tracking Events**:
```cpp
// Called from Game class when events occur
void onDaySurvived(int day) {
    updateProgress(ACH_SURVIVOR_7_DAYS, day);
    updateProgress(ACH_SURVIVOR_30_DAYS, day);
}

void onWolfRecruited() {
    wolvesRecruited++;
    updateProgress(ACH_PACK_LEADER, wolvesRecruited);
}
```

**Progress Checking**:
```cpp
void updateProgress(AchievementID id, int value) {
    Achievement* ach = getAchievement(id);
    if (ach && !ach->unlocked) {
        ach->progress = min(ach->target, value);
        if (ach->progress >= ach->target) {
            unlockAchievement(id);
        }
    }
}
```

---

### 9. SaveSystem

**File**: `SaveSystem.cpp/h`

**Purpose**: Serialize/deserialize game state to files.

**Save Format**:
```
[Binary File: .wgs format]
├─ Metadata
│  ├─ Save time (time_t)
│  ├─ Current day (int)
│  └─ Save name (string)
│
├─ Wolf Stats
│  └─ WolfStats struct (direct binary)
│
├─ Inventory Items
│  ├─ Count (size_t)
│  └─ For each item:
│     ├─ Name length + name
│     ├─ Description length + description
│     ├─ Type, effect value, quantity
│
├─ Pack Members
│  └─ (similar serialization)
│
└─ Event Log
   └─ (string vector serialization)
```

**Key Methods**:
```cpp
bool saveToSlot(int slot, const GameSaveData& data);
bool loadFromSlot(int slot, GameSaveData& data);
bool autoSave(const GameSaveData& data);
```

**Directory Structure**:
```
saves/
├─ save_slot_1.wgs
├─ save_slot_2.wgs
├─ save_slot_3.wgs
├─ save_slot_4.wgs
├─ save_slot_5.wgs
└─ autosave.wgs
```

---

### 10. ASCIIArt System

**File**: `ASCIIArt.cpp/h`

**Purpose**: Provide visual ASCII representations.

**Categories**:

```cpp
class ASCIIArt {
public:
    // Wolf expressions
    std::string getWolfArt(int mood);      // 0=normal, 1=alert, 2=injured, 3=happy
    std::string getWolfHowling();
    std::string getWolfHunting();
    
    // Scenery
    std::string getForestScene();
    std::string getCaveScene();
    std::string getMountainScene();
    
    // Creatures
    std::string getDeer();
    std::string getBear();
    std::string getRabbit();
    
    // Weather
    std::string getSnowfall();
    std::string getRain();
    std::string getFog();
    
    // Status bars
    std::string getHealthIndicator(int health);
    std::string getHungerIndicator(int hunger);
    
    // Animations
    std::vector<std::string> getHuntAnimation();
    std::vector<std::string> getTravelAnimation();
    
    // Endings
    std::string getAlphaEndingArt();
    std::string getLoneEndingArt();
};
```

**Health Bar Example**:
```cpp
std::string getHealthIndicator(int health) {
    std::string bar;
    int bars = health / 10;  // 10 segments
    
    for (int i = 0; i < 10; i++) {
        if (i < bars) {
            if (health > 70) bar += "█";       // Full blocks
            else if (health > 30) bar += "▓";  // Medium blocks
            else bar += "▒";                    // Light blocks
        } else {
            bar += "░";  // Empty blocks
        }
    }
    return "Health: [" + bar + "] " + std::to_string(health) + "%";
}

// Output examples:
// Health: [████████░░] 80%
// Health: [▓▓▓▓▓░░░░░] 50%
// Health: [▒▒░░░░░░░░] 20%
```

---

### 11. SoundSystem

**File**: `SoundSystem.cpp/h`

**Purpose**: Provide audio feedback (console-based).

**Sound Map**:
```cpp
class SoundSystem {
private:
    std::map<std::string, std::string> soundMap;
    // "howl" -> "AWWWOOOOOOOO!"
    // "growl" -> "GRRRRRRR!"
    // "hunt" -> "*panting* *running*"
    
public:
    void playSound(const std::string& soundName);
    void playHowl();
    void playGrowl();
    void playForestAmbiance();
};
```

**Platform-Specific Beeps**:
```cpp
void consoleBeep(int frequency, int duration) {
#ifdef _WIN32
    Beep(frequency, duration);  // Windows API
#else
    std::cout << "\a";  // ANSI bell
    usleep(duration * 1000);
#endif
}
```

---

## 🔄 System Interactions

### Main Game Loop Flow

```
┌─────────────────────────────────────────┐
│  Initialize Game                        │
│  ├─ Build Decision Tree                │
│  ├─ Initialize Event System             │
│  ├─ Load Achievements                   │
│  └─ Setup Save System                   │
└─────────────────────────────────────────┘
              │
              ▼
┌─────────────────────────────────────────┐
│  Game Loop                              │
│  ┌──────────────────────────────────┐  │
│  │ 1. Render UI                     │  │
│  │    ├─ Display scenario           │  │
│  │    ├─ Show stats & ASCII art    │  │
│  │    ├─ Present choices            │  │
│  │    └─ Render windows             │  │
│  │                                   │  │
│  │ 2. Get User Input                │  │
│  │    └─ Process mouse/keyboard     │  │
│  │                                   │  │
│  │ 3. Process Choice                │  │
│  │    ├─ Check energy cost          │  │
│  │    ├─ Apply stat effects         │  │
│  │    ├─ Navigate to next node      │  │
│  │    └─ Update event log           │  │
│  │                                   │  │
│  │ 4. Update Systems                │  │
│  │    ├─ Process action queue       │  │
│  │    ├─ Generate random events     │  │
│  │    ├─ Update pack loyalty        │  │
│  │    ├─ Check achievements         │  │
│  │    └─ Auto-save check            │  │
│  │                                   │  │
│  │ 5. Check Win/Lose                │  │
│  │    ├─ Health = 0? Death ending   │  │
│  │    ├─ At ending node? Show art   │  │
│  │    └─ Achievement unlocked?      │  │
│  └──────────────────────────────────┘  │
└─────────────────────────────────────────┘
```

### Choice Processing Pipeline

```
User clicks choice
    │
    ▼
Check energy cost
    │
    ├─ Sufficient? → Continue
    └─ Insufficient? → Show error, return
    │
    ▼
Apply stat effects
    ├─ WolfStats.applyEffects(choice.effects)
    ├─ Clamp values to 0-100
    └─ Update UI indicators
    │
    ▼
Navigate story
    ├─ Get next node by ID
    ├─ If ending node, trigger end sequence
    └─ Update current node pointer
    │
    ▼
Trigger side effects
    ├─ Check if action completed → Give rewards
    ├─ Roll for random events → Add to queue
    ├─ Update achievement progress
    ├─ Play sound effects
    └─ Add to event log
    │
    ▼
Save state history
    └─ Push to undo stack (max 5 states)
```

---

## 🧩 Design Patterns Used

### 1. **Singleton Pattern** (Implicit)
- Game class manages single instance of each system
- Systems don't communicate directly, go through Game

### 2. **Factory Pattern**
```cpp
// ActionQueue::createHuntAction()
static GameAction createHuntAction() {
    std::vector<std::string> stages = {
        "Tracking prey...",
        "Closing in...",
        "Final chase...",
        "Making the kill..."
    };
    return GameAction(ActionType::HUNT, "Hunting", 4, stages);
}
```

### 3. **Command Pattern**
```cpp
struct GameState {
    DecisionNode* currentNode;
    WolfStats stats;
    Inventory inventory;
    int day;
};

// Undo functionality
GameState previous = stateHistory.pop();
currentNode = previous.currentNode;
wolfStats = previous.stats;
// ... restore state
```

### 4. **Observer Pattern** (Implicit)
```cpp
// Game notifies systems of events
void Game::makeChoice(int index) {
    // ... process choice
    
    // Notify systems
    if (huntSuccessful) {
        achievementSystem.onHuntSuccess();
        soundSystem.playVictory();
    }
}
```

### 5. **State Pattern**
```cpp
enum class GameScreen {
    MAIN_MENU,
    PLAYING,
    GAME_OVER
};

void Game::render() {
    switch (currentScreen) {
        case GameScreen::MAIN_MENU:
            renderMainMenu();
            break;
        case GameScreen::PLAYING:
            renderGameScreen();
            break;
        case GameScreen::GAME_OVER:
            renderGameOver();
            break;
    }
}
```

---

## 💾 Memory Management

### Stack vs Heap Allocation

**Stack**:
```cpp
// System objects in Game class
DecisionTree decisionTree;     // Lives on stack
WolfStats wolfStats;           // Lives on stack
std::vector<std::string> log;  // Container on stack, data on heap
```

**Heap**:
```cpp
// Decision tree nodes
DecisionNode* node = new DecisionNode(id, text);  // Manual management

// Inventory linked list
InventoryItem* newItem = new InventoryItem(...);  // Manual management

// Action queue current action
std::unique_ptr<GameAction> currentAction;  // Smart pointer, auto-managed
```

### Resource Management

**RAII Principle**:
```cpp
class Inventory {
public:
    Inventory() : head(nullptr), itemCount(0) {}
    
    ~Inventory() {
        clear();  // Cleanup in destructor
    }
    
    void clear() {
        while (head) {
            InventoryItem* temp = head;
            head = head->next;
            delete temp;  // Free each node
        }
        itemCount = 0;
    }
};
```

**Copy Semantics**:
```cpp
// Deep copy constructor
Inventory::Inventory(const Inventory& other) {
    InventoryItem* current = other.head;
    while (current) {
        addItem(InventoryItem(*current));
        current = current->next;
    }
}

// Assignment operator
Inventory& Inventory::operator=(const Inventory& other) {
    if (this != &other) {
        clear();  // Clean existing data
        // Copy from other
    }
    return *this;
}
```

**Smart Pointers**:
```cpp
class ActionQueue {
private:
    std::unique_ptr<GameAction> currentAction;
    
public:
    void completeCurrent() {
        currentAction.reset();  // Auto-deletes, no manual delete needed
    }
};
```

---

## 🔍 Error Handling

### Input Validation
```cpp
bool Inventory::addItem(const InventoryItem& item) {
    if (isFull()) {
        std::cout << "Inventory full!\n";
        return false;  // Graceful failure
    }
    // ... proceed
    return true;
}
```

### Null Pointer Checks
```cpp
DecisionNode* DecisionTree::getNodeById(int id) {
    for (DecisionNode* node : allNodes) {
        if (node->id == id) {
            return node;
        }
    }
    return nullptr;  // Not found
}

// Caller checks:
DecisionNode* next = tree.getNodeById(choice.nextNodeId);
if (next) {
    currentNode = next;
} else {
    // Handle error: invalid node ID
    addEvent("ERROR: Story path broken");
}
```

### File Operations
```cpp
bool SaveSystem::saveToSlot(int slot, const GameSaveData& data) {
    if (!isValidSlot(slot)) return false;
    
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open save file\n";
        return false;
    }
    
    // Write data
    // ...
    
    file.close();
    return true;
}
```

---

## 🚀 Performance Considerations

### Algorithm Complexity

**Inventory Operations**:
- Add: O(n) - must check for duplicates
- Use: O(n) - must find item
- Remove: O(n) - must find and unlink
- Display: O(n) - iterate all

**Pack Operations**:
- Add: O(1) - add to front
- Remove: O(n) - must find
- Calculate bonuses: O(n) - iterate all
- Check challenges: O(n) - check all members

**Decision Tree**:
- Build: O(n) - create all nodes once
- Navigate: O(1) - direct pointer access or O(n) by ID
- Get choices: O(m) - m = number of choices per node

**Event System**:
- Add event: O(log n) - priority queue insert
- Get next: O(log n) - priority queue extraction
- Random event: O(n) - weighted selection

### Optimization Opportunities

**Inventory**: Could use hash map for O(1) lookup
```cpp
// Current: linked list O(n)
// Alternative: std::unordered_map<std::string, InventoryItem>
```

**Pack**: Could use hash map for member lookup
```cpp
// Current: linked list O(n)
// Alternative: std::unordered_map<std::string, PackMember>
```

**Decision Tree**: Could cache frequently accessed nodes
```cpp
std::unordered_map<int, DecisionNode*> nodeCache;
```

---

## 🧪 Testing Considerations

### Unit Testing (Suggested)

```cpp
// Test stat application
TEST(WolfStatsTest, ApplyHealthEffect) {
    WolfStats stats;
    stats.health = 50;
    stats.applyEffect(StatEffect(STAT_HEALTH, 30));
    EXPECT_EQ(stats.health, 80);
}

// Test stat clamping
TEST(WolfStatsTest, HealthCappedAt100) {
    WolfStats stats;
    stats.health = 90;
    stats.applyEffect(StatEffect(STAT_HEALTH, 50));
    EXPECT_EQ(stats.health, 100);
}

// Test inventory
TEST(InventoryTest, AddAndRemove) {
    Inventory inv;
    InventoryItem item("Herb", ItemType::HERB, 15, 1);
    EXPECT_TRUE(inv.addItem(item));
    EXPECT_TRUE(inv.hasItem("Herb"));
    EXPECT_TRUE(inv.removeItem("Herb"));
    EXPECT_FALSE(inv.hasItem("Herb"));
}
```

### Integration Testing

Test system interactions:
- Choice → Stat change → Achievement unlock
- Hunt action → Reduce hunger → Feed pack
- Low health → Use herb → Health restored

---

## 📚 Further Reading

For more details on specific systems:
- [README.md](README.md) - Project overview
- [BUILD.md](BUILD.md) - Compilation instructions
- [GAMEPLAY.md](GAMEPLAY.md) - Game mechanics

For C++ concepts used:
- STL containers (vector, queue, priority_queue, map)
- Smart pointers (unique_ptr)
- RAII and resource management
- Operator overloading
- Linked list implementation
- Binary tree traversal

---

**Happy Coding! 🐺**
