// src/Game.h
#ifndef GAME_H
#define GAME_H

#include "DecisionTree.h"
#include "EventSystem.h"
#include "Inventory.h"
#include "Types.h"
#include "Pack.h"
#include "ActionQueue.h"
#include "SaveSystem.h"
#include "ASCIIArt.h"
#include "AchievementSystem.h"
#include "SoundSystem.h"
#include <string>
#include <vector>
#include <stack>

// Game screen enum
enum class GameScreen {
    MAIN_MENU,
    PLAYING,
    GAME_OVER
};

// Game state structure for undo functionality
struct GameState {
    DecisionNode* currentNode;
    WolfStats stats;
    Inventory inventory;
    std::vector<std::string> eventLog;
    int day;
    
    GameState() : currentNode(nullptr), day(1) {}
    
    GameState(DecisionNode* node, const WolfStats& s, const Inventory& inv, 
              const std::vector<std::string>& log, int d)
        : currentNode(node), stats(s), inventory(inv), eventLog(log), day(d) {}
};

// Stack-based history for undo functionality
class GameStateHistory {
private:
    std::stack<GameState> historyStack;
    const int MAX_HISTORY = 5;
    
public:
    void push(const GameState& state) {
        if (historyStack.size() >= MAX_HISTORY) {
            std::stack<GameState> temp;
            while (historyStack.size() > MAX_HISTORY - 1) {
                historyStack.pop();
            }
        }
        historyStack.push(state);
    }
    
    GameState pop() {
        if (!historyStack.empty()) {
            GameState state = historyStack.top();
            historyStack.pop();
            return state;
        }
        return GameState();
    }
    
    GameState peek() const {
        if (!historyStack.empty()) {
            return historyStack.top();
        }
        return GameState();
    }
    
    size_t size() const { return historyStack.size(); }
    bool empty() const { return historyStack.empty(); }
    void clear() { while (!historyStack.empty()) historyStack.pop(); }
};

// Main Game class
class Game {
private:
    // Core game systems
    DecisionTree decisionTree;
    EventSystem eventSystem;
    Inventory inventory;
    GameStateHistory stateHistory;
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
    int decisionsSinceLastSave;
    std::string currentLocation;
    bool showingPackWindow;
    bool showingActionQueueWindow;
    bool showingSaveLoadWindow;
    
    // UI state
    GameScreen currentScreen;
    std::string gameEnding;
    int currentDay;
    bool showingInventory;
    bool showingStats;
    bool undoAvailable;
    bool showingAchievementsWindow;
    bool soundEnabled;
    
public:
    // Constructor and core methods
    Game();
    void initialize();
    void update();
    void render();
    
    // Game actions
    void startNewGame();
    void makeChoice(int choiceIndex);
    void useItem(const std::string& itemName);
    bool undoLastAction();
    void saveState();
    
    // Event handling
    void addEvent(const std::string& event);
    void applyEvent(const GameEvent& event);
    void processEvents();
    
    // Pack management
    bool recruitWolf(const std::string& name, WolfRole role, int strength, int huntingSkill);
    bool hasWolfInPack(const std::string& name);
    void feedPack();
    void updatePackLoyalty(int change);
    void processPackChallenges();
    
    // Action management
    void startHunt();
    void startScout();
    void processActionQueue();
    
    // Save/Load
    bool saveGame(int slot, const std::string& saveName);
    bool loadGame(int slot);
    bool autoSave();
    bool loadAutoSave();
    
private:
    // Rendering methods
    void renderMainMenu();
    void renderGameScreen();
    void renderGameOver();
    
    // Game screen sub-components
    void renderTopBar();
    void renderScenarioPanel();
    void renderRightPanel();
    void renderEventLog();
    void renderInventoryWindow();
    void renderStatsWindow();
    void renderPackWindow();
    void renderActionQueueWindow();
    void renderSaveLoadWindow();

    void renderAchievementsWindow();
    void renderSoundSettingsWindow();
    void renderHelpWindow();
    
    // Add achievement triggers
    void triggerAchievementCheck();
    void updateAchievements();
    
    // Add ASCII art display
    void renderASCIIArt();
    
    // Add sound controls
    void toggleSound();
};

#endif