// src/Game.cpp - COMPLETE VERSION WITH render() METHOD - FIXED
#include "Game.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <random>
// Game constructor
Game::Game()
    : currentScreen(GameScreen::MAIN_MENU),
      currentDay(1),
      showingInventory(false),
      showingStats(false),
      showingPackWindow(false),
      showingActionQueueWindow(false),
      showingSaveLoadWindow(false),
      undoAvailable(false),
      currentNode(nullptr),
      decisionsSinceLastSave(0),
      currentLocation("Wilderness")
    {
    wolfStats = WolfStats();
    eventSystem.initialize();
    decisionTree.buildTree();
    currentNode = decisionTree.getStartNode();
    
    if (!currentNode) {
        std::cerr << "ERROR: Failed to get start node from decision tree!" << std::endl;
    }
    
    inventory.clear();
    stateHistory.clear();
    eventLog.clear();
}

void Game::renderHelpWindow() {
    ImGui::SetNextWindowSize(ImVec2(500, 600), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), 
                           ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    if (ImGui::Begin("Game Help & Tutorial", nullptr, 
                    ImGuiWindowFlags_NoCollapse)) {
        
        if (ImGui::BeginTabBar("HelpTabs")) {
            
            if (ImGui::BeginTabItem("Getting Started")) {
                ImGui::TextWrapped("Welcome to Wolf Survival Adventure!");
                ImGui::Spacing();
                ImGui::TextWrapped("You are a lone wolf separated from your pack. Your goal is to survive for 30 days in the wilderness.");
                ImGui::Spacing();
                ImGui::Text("Controls:");
                ImGui::BulletText("Click on choice buttons to make decisions");
                ImGui::BulletText("Monitor your stats (Health, Hunger, Energy, Reputation)");
                ImGui::BulletText("Use items from inventory when needed");
                ImGui::BulletText("Recruit wolves to form a pack for bonuses");
                ImGui::BulletText("Use Undo button to reverse last decision");
                ImGui::EndTabItem();
            }
            
            if (ImGui::BeginTabItem("Stats Guide")) {
                ImGui::Text("Health (❤️):");
                ImGui::BulletText("Decreases when injured or starving");
                ImGui::BulletText("At 0: Game Over");
                ImGui::BulletText("Restore with herbs or resting");
                
                ImGui::Text("Hunger (🍖):");
                ImGui::BulletText("Increases over time (3 per day)");
                ImGui::BulletText("Above 80: Health decreases");
                ImGui::BulletText("At 100: Game Over");
                ImGui::BulletText("Reduce by hunting or eating");
                
                ImGui::Text("Energy (⚡):");
                ImGui::BulletText("Required for actions");
                ImGui::BulletText("Restore by resting");
                ImGui::BulletText("Low energy limits choices");
                
                ImGui::Text("Reputation (🏆):");
                ImGui::BulletText("Affects wolf interactions");
                ImGui::BulletText("High reputation helps recruitment");
                ImGui::BulletText("Gained by successful leadership");
                ImGui::EndTabItem();
            }
            
            if (ImGui::BeginTabItem("Tips & Strategies")) {
                ImGui::TextWrapped("Survival Tips:");
                ImGui::Spacing();
                ImGui::BulletText("Always prioritize food when hunger is above 50");
                ImGui::BulletText("Rest when energy is below 30");
                ImGui::BulletText("Build a pack for hunting and defense bonuses");
                ImGui::BulletText("Save healing items for emergencies");
                ImGui::BulletText("Explore different paths to find resources");
                ImGui::Spacing();
                ImGui::Text("Multiple Endings:");
                ImGui::BulletText("Alpha Wolf: Form a strong pack and lead");
                ImGui::BulletText("Lone Wanderer: Survive alone successfully");
                ImGui::BulletText("Reunion: Find your original pack");
                ImGui::BulletText("Tragic Death: Various failure conditions");
                ImGui::EndTabItem();
            }
            
            if (ImGui::BeginTabItem("Achievements")) {
                ImGui::TextWrapped("Complete challenges to unlock achievements!");
                ImGui::Spacing();
                ImGui::Text("Some achievements to aim for:");
                ImGui::BulletText("Survivor: Survive 7 and 30 days");
                ImGui::BulletText("Pack Leader: Recruit 5 wolves");
                ImGui::BulletText("Hunter Master: Successfully hunt 10 times");
                ImGui::BulletText("Completionist: Unlock all endings");
                ImGui::BulletText("Perfect Health: Maintain 100 health for 5 days");
                ImGui::EndTabItem();
            }
            
            ImGui::EndTabBar();
        }
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            // Close window
        }
    }
    ImGui::End();
}


void Game::renderAchievementsWindow() {
    ImGui::SetNextWindowSize(ImVec2(600, 500), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), 
                           ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    if (ImGui::Begin("Achievements", &showingAchievementsWindow)) {
        auto allAchievements = achievementSystem.getAllAchievements();
        int unlocked = achievementSystem.getTotalUnlocked();
        int total = achievementSystem.getTotalAchievements();
        
        ImGui::Text("Progress: %d/%d (%.1f%%)", unlocked, total, 
                   (float)unlocked/total * 100.0f);
        ImGui::ProgressBar((float)unlocked/total, ImVec2(-1, 20));
        ImGui::Separator();
        
        // Display achievements in a table
        ImGui::BeginChild("AchievementList", ImVec2(0, 0), true);
        
        for (const auto& ach : allAchievements) {
            ImGui::PushID(ach.name.c_str());
            
            ImGui::BeginGroup();
            
            // Icon and name
            ImGui::Text("%s %s", ach.icon.c_str(), ach.name.c_str());
            
            // Description
            ImGui::SameLine(200);
            ImGui::TextDisabled("%s", ach.description.c_str());
            
            // Progress
            ImGui::SameLine(400);
            if (ach.unlocked) {
                ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(100, 200, 100, 255));
                ImGui::Text("UNLOCKED");
                ImGui::PopStyleColor();
            } else {
                ImGui::Text("%d/%d", ach.progress, ach.target);
                float progress = (float)ach.progress / ach.target;
                ImGui::SameLine(450);
                ImGui::ProgressBar(progress, ImVec2(100, 15));
            }
            
            ImGui::EndGroup();
            
            ImGui::Separator();
            ImGui::PopID();
        }
        
        ImGui::EndChild();
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            showingAchievementsWindow = false;
        }
    }
    ImGui::End();
}

void Game::startScout() {
    GameAction scoutAction = ActionQueue::createScoutAction();
    if (actionQueue.addAction(scoutAction)) {
        addEvent("Started scouting area... (3 turns)");
        wolfStats.energy -= 10;
    } else {
        addEvent("Action queue is full!");
    }
}
void Game::triggerAchievementCheck() {
    // Check health achievement
    if (wolfStats.health == 100) {
        static int perfectHealthDays = 0;
        perfectHealthDays++;
        if (perfectHealthDays >= 5) {
            
            achievementSystem.onHealthFull();
        }
    } else {
        static int perfectHealthDays = 0;
    }
}
// Initialize game
void Game::initialize() {
    addEvent("Journey begins...");
    
    // Add some starting items
    inventory.addItem(InventoryItem("Dried Meat", "Emergency rations", ItemType::FOOD, 20, 1));
    inventory.addItem(InventoryItem("Healing Herbs", "Basic medicinal herbs", ItemType::HERB, 15, 1));
}
// Update game logic
void Game::update() {
    // Only update game logic when playing
    if (currentScreen != GameScreen::PLAYING) {
        return;
    }
    triggerAchievementCheck();
    // Don't update if we're at an ending
    if (currentNode && currentNode->isEnding) {
        // Automatically transition to game over after a moment
        static int endingFrames = 0;
        endingFrames++;
        if (endingFrames > 60) { // After ~1 second at 60fps
            gameEnding = currentNode->endingText;
            currentScreen = GameScreen::GAME_OVER;
            addEvent("=== GAME END ===");
            endingFrames = 0;
        }
        return;
    }
    
    // Process any pending events from event system
    if (eventSystem.hasEvents()) {
        GameEvent nextEvent = eventSystem.getNextEvent();
        applyEvent(nextEvent);
    }
    
    // Check game over conditions
    if (wolfStats.isDead()) {
        currentScreen = GameScreen::GAME_OVER;
        if (wolfStats.health <= 0) {
            gameEnding = "TRAGIC DEATH ENDING\n\nYou succumbed to your injuries in the wilderness.\nThe cold forest claims another victim.";
        } else {
            gameEnding = "STARVATION ENDING\n\nYou starved to death, alone in the wilderness.\nYour story ends here, forgotten in the snow.";
        }
        addEvent("=== GAME OVER ===");
    } else if (currentDay > 30) {
        currentScreen = GameScreen::GAME_OVER;
        if (wolfStats.reputation > 70) {
            gameEnding = "ALPHA WOLF ENDING\n\nAfter 30 days of survival, you've proven yourself!\nYou formed a powerful pack and became a respected alpha leader.";
        } else {
            gameEnding = "LONE SURVIVOR ENDING\n\nYou survived 30 brutal days alone in the wilderness.\nYour strength and independence are legendary.";
        }
        addEvent("=== 30 DAYS SURVIVED ===");
    }
        // Process action queue if in playing state
    if (currentScreen == GameScreen::PLAYING) {
        processActionQueue();
    }
    
    // Check for pack challenges
    if (currentScreen == GameScreen::PLAYING && wolfPack.getPackSize() > 0) {
        processPackChallenges();
    }
    
    // Auto-save every 5 decisions
    if (decisionsSinceLastSave >= 5) {
        autoSave();
        decisionsSinceLastSave = 0;
    }
}


// Render game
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
    
    // Render popup windows
    if (showingInventory) {
        renderInventoryWindow();
    }
    if (showingStats) {
        renderStatsWindow();
    }
    if (showingPackWindow) {
        renderPackWindow();
    }
    if (showingActionQueueWindow) {
        renderActionQueueWindow();
    }
    if (showingSaveLoadWindow) {
        renderSaveLoadWindow();
    }
}

// Apply event effects
void Game::applyEvent(const GameEvent& event) {
    if (event.name == "No Event" || event.name == "No Events") return;
    
    std::stringstream ss;
    ss << "[EVENT] " << event.name << ": " << event.description;
    addEvent(ss.str());
    
    // Apply stat effects
    for (const auto& effect : event.effects) {
        switch (effect.stat) {
            case STAT_HEALTH:
                wolfStats.health += effect.value;
                break;
            case STAT_HUNGER:
                wolfStats.hunger += effect.value;
                break;
            case STAT_ENERGY:
                wolfStats.energy += effect.value;
                break;
            case STAT_REPUTATION:
                wolfStats.reputation += effect.value;
                break;
        }
    }
    
    // Clamp stats
    wolfStats.health = std::min(100, std::max(0, wolfStats.health));
    wolfStats.hunger = std::min(100, std::max(0, wolfStats.hunger));
    wolfStats.energy = std::min(100, std::max(0, wolfStats.energy));
    wolfStats.reputation = std::min(100, std::max(0, wolfStats.reputation));
}

// Process events from queue
void Game::processEvents() {
    // Weather events (15% chance per day)
    if ((std::rand() % 100) < 15) {
        GameEvent weatherEvent = eventSystem.generateWeatherEvent();
        applyEvent(weatherEvent);
    }
    
    // Threat events (10% chance per day)
    if ((std::rand() % 100) < 10) {
        GameEvent threatEvent = eventSystem.generateThreatEvent();
        applyEvent(threatEvent);
    }
    
    // Opportunity events (20% chance per day)
    if ((std::rand() % 100) < 20) {
        GameEvent opportunityEvent = eventSystem.generateOpportunityEvent();
        applyEvent(opportunityEvent);
    }
}

// Save current game state for undo
void Game::saveState() {
    GameState state;
    state.currentNode = currentNode;
    state.stats = wolfStats;
    state.inventory = inventory;
    state.eventLog = eventLog;
    state.day = currentDay;
    
    stateHistory.push(state);
    undoAvailable = true;
}

// Undo last action
bool Game::undoLastAction() {
    if (stateHistory.size() < 2) return false; // Need at least current + previous
    
    // Pop current state
    stateHistory.pop();
    
    // Restore previous state
    GameState previousState = stateHistory.peek();
    
    currentNode = previousState.currentNode;
    wolfStats = previousState.stats;
    inventory = previousState.inventory;
    eventLog = previousState.eventLog;
    currentDay = previousState.day;
    
    addEvent("Undone last action.");
    
    undoAvailable = (stateHistory.size() > 1);
    return true;
}

void Game::startNewGame(){
    // DO NOT rebuild the tree - it's already built
    
    // Reset to start node
    currentNode = decisionTree.getStartNode();
    
    if (!currentNode) {
        std::cerr << "ERROR: Cannot start new game - no start node!" << std::endl;
        return;
    }
    
    // Reset game state
    wolfStats = WolfStats();
    currentDay = 1;
    gameEnding = "";
    
    // Clear inventory and add starting items
    inventory.clear();
    inventory.addItem(InventoryItem("Dried Meat", "Emergency rations", ItemType::FOOD, 20, 1));
    inventory.addItem(InventoryItem("Healing Herbs", "Basic medicinal herbs", ItemType::HERB, 15, 1));
    
    // Clear undo stack
    stateHistory.clear();
    undoAvailable = false;
    
    // Clear event log
    eventLog.clear();
    
    // Add initial event
    addEvent("=== A NEW JOURNEY BEGINS ===");
    addEvent("You wake up disoriented after the storm...");
    
    // Change to playing screen
    currentScreen = GameScreen::PLAYING;
}

// Make a choice in the current scenario
void Game::makeChoice(int choiceIndex) {
    if (!currentNode) {
        addEvent("ERROR: No current node!");
        std::cerr << "makeChoice called with null currentNode!" << std::endl;
        return;
    }
    
    if (currentNode->isEnding) {
        addEvent("The story has ended. Start a new game to continue.");
        return;
    }
    
    auto availableChoices = decisionTree.getAvailableChoices(currentNode, wolfStats);
    
    if (choiceIndex < 0 || choiceIndex >= static_cast<int>(availableChoices.size())) {
        addEvent("Invalid choice!");
        std::cerr << "Invalid choice index: " << choiceIndex << " (available: " << availableChoices.size() << ")" << std::endl;
        return;
    }
    
    const Choice& choice = availableChoices[choiceIndex];
    
    // Check energy
    if (wolfStats.energy < choice.energyCost) {
        addEvent("Not enough energy for this choice!");
        return;
    }
    
    // Save state before making choice (for undo)
    saveState();
    
    // Apply energy cost
    wolfStats.energy -= choice.energyCost;
    
    // Apply stat effects
    for (const auto& effect : choice.effects) {
        switch (effect.stat) {
            case STAT_HEALTH:
                wolfStats.health += effect.value;
                addEvent(effect.value < 0 ? 
                    "Health decreased by " + std::to_string(-effect.value) + "." :
                    "Health increased by " + std::to_string(effect.value) + ".");
                break;
            case STAT_HUNGER:
                wolfStats.hunger += effect.value;
                addEvent(effect.value < 0 ? 
                    "Hunger decreased by " + std::to_string(-effect.value) + "." :
                    "Hunger increased by " + std::to_string(effect.value) + ".");
                break;
            case STAT_ENERGY:
                wolfStats.energy += effect.value;
                addEvent(effect.value < 0 ? 
                    "Energy decreased by " + std::to_string(-effect.value) + "." :
                    "Energy increased by " + std::to_string(effect.value) + ".");
                break;
            case STAT_REPUTATION:
                wolfStats.reputation += effect.value;
                addEvent(effect.value < 0 ? 
                    "Reputation decreased by " + std::to_string(-effect.value) + "." :
                    "Reputation increased by " + std::to_string(effect.value) + ".");
                break;
        }
    }
    
    // Clamp stats
    wolfStats.health = std::min(100, std::max(0, wolfStats.health));
    wolfStats.hunger = std::min(100, std::max(0, wolfStats.hunger));
    wolfStats.energy = std::min(100, std::max(0, wolfStats.energy));
    wolfStats.reputation = std::min(100, std::max(0, wolfStats.reputation));
    
    // Log the choice
    std::stringstream ss;
    ss << "Day " << currentDay << ": " << choice.text << " - " << choice.description;
    addEvent(ss.str());
    
    // Move to next node
    DecisionNode* nextNode = decisionTree.makeChoice(currentNode, choice);
    if (nextNode) {
        currentNode = nextNode;
        
        // Increment day
        currentDay++;
        
        // Add day summary
        addEvent("--- Day " + std::to_string(currentDay) + " begins ---");
        
        // Process random events
        processEvents();
    } else {
        addEvent("Error: Could not find next node!");
        std::cerr << "makeChoice: nextNode is null for choice " << choice.text << std::endl;
    }
}

// Use an item from inventory
void Game::useItem(const std::string& itemName) {
    int effect = 0;
    if (inventory.useItem(itemName, effect)) {
        if (itemName.find("Meat") != std::string::npos) {
            wolfStats.hunger = std::max(0, wolfStats.hunger - effect);
            addEvent("Ate " + itemName + ". Hunger reduced by " + std::to_string(effect) + ".");
        } else if (itemName.find("Herb") != std::string::npos) {
            wolfStats.health = std::min(100, wolfStats.health + effect);
            addEvent("Used " + itemName + ". Health increased by " + std::to_string(effect) + ".");
        } else if (itemName.find("Pelt") != std::string::npos) {
            wolfStats.energy = std::min(100, wolfStats.energy + effect);
            addEvent("Used " + itemName + ". Energy increased by " + std::to_string(effect) + ".");
        }
    } else {
        addEvent("Cannot use " + itemName + " (not in inventory).");
    }
}

// Add event to log
void Game::addEvent(const std::string& event) {
    std::string timestamp = "[" + std::to_string(currentDay) + "] ";
    eventLog.push_back(timestamp + event);
    
    // Keep only last 15 events
    if (eventLog.size() > 15) {
        eventLog.erase(eventLog.begin());
    }
}

// Render main menu - FIXED VERSION
void Game::renderMainMenu() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    if (!viewport) {
        return;
    }

    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);

    if (ImGui::Begin("Main Menu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings)) {
        float centerX = ImGui::GetWindowSize().x * 0.5f;
        
        ImGui::SetCursorPosX(centerX - 100);
        ImGui::SetCursorPosY(100);
        ImGui::Text("WOLF SURVIVAL");

        ImGui::SetCursorPosX(centerX - 100);
        ImGui::SetCursorPosY(200);
        if (ImGui::Button("NEW GAME", ImVec2(200, 50))) {
            startNewGame();
        }
    }
    ImGui::End();
}

void Game::renderASCIIArt() {
    // Fixed ASCII art display - no nested BeginChild calls
    ImVec2 asciiSize(200, 150);
    
    // Create child window for ASCII art
    bool asciiVisible = ImGui::BeginChild("ASCIIPanel", asciiSize, true, 
                                         ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    
    if (asciiVisible) {
        // Determine which ASCII art to show based on game state
        std::string ascii;
        if (currentNode && currentNode->scenario.find("hunt") != std::string::npos) {
            ascii = asciiArt.getWolfHunting();
        } else if (wolfStats.health < 30) {
            ascii = asciiArt.getWolfInjured();
        } else if (wolfPack.getPackSize() > 0) {
            ascii = asciiArt.getWolfAlpha();
        } else if (wolfStats.energy < 30) {
            ascii = asciiArt.getWolfResting();
        } else {
            ascii = asciiArt.getWolfArt(0);
        }
        
        // Display ASCII art
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(200, 200, 150, 255));
        ImGui::TextWrapped("%s", ascii.c_str());
        ImGui::PopStyleColor();
        
        // Display status bars
        ImGui::Separator();
        ImGui::Text("%s", asciiArt.getHealthIndicator(wolfStats.health).c_str());
        ImGui::Text("%s", asciiArt.getHungerIndicator(wolfStats.hunger).c_str());
        ImGui::Text("%s", asciiArt.getEnergyIndicator(wolfStats.energy).c_str());
    }
    
    // CRITICAL: Must use EndChild() here
    ImGui::EndChild();
}

// Render game screen
void Game::renderGameScreen() {
    // Main game window setup
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    
    bool mainWindowVisible = ImGui::Begin("Game Screen", nullptr, 
        ImGuiWindowFlags_NoDecoration | 
        ImGuiWindowFlags_NoMove | 
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBackground);
    
    if (!mainWindowVisible) {
        ImGui::End();
        return;
    }
    
    // Background
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 windowPos = ImGui::GetWindowPos();
    ImVec2 windowSize = ImGui::GetWindowSize();
    drawList->AddRectFilled(windowPos, 
                           ImVec2(windowPos.x + windowSize.x, windowPos.y + windowSize.y), 
                           IM_COL32(15, 15, 25, 255));
    
    // Top bar
    renderTopBar();
    
    // Layout calculations
    float topBarHeight = 60;
    float bottomPanelHeight = 140;
    float availableHeight = windowSize.y - topBarHeight - bottomPanelHeight - 20;
    float leftWidth = windowSize.x * 0.65f;
    float rightWidth = windowSize.x * 0.35f - 10;
    
    // ASCII Panel - FIXED: Call renderASCIIArt which handles its own BeginChild/EndChild
    ImGui::SetCursorPos(ImVec2(10, topBarHeight + 10));
    renderASCIIArt();
    
    // Scenario Panel
    ImGui::SetCursorPos(ImVec2(10, topBarHeight + 170));
    bool leftPanelVisible = ImGui::BeginChild("ScenarioPanel", ImVec2(leftWidth, availableHeight - 160), true);
    if (leftPanelVisible) {
        renderScenarioPanel();
    }
    ImGui::EndChild();
    
    // Stats Panel  
    ImGui::SetCursorPos(ImVec2(leftWidth + 20, topBarHeight + 10));
    bool rightPanelVisible = ImGui::BeginChild("StatsPanel", ImVec2(rightWidth, availableHeight), true);
    if (rightPanelVisible) {
        renderRightPanel();
    }
    ImGui::EndChild();
    
    // Event Log Panel
    ImGui::SetCursorPos(ImVec2(10, windowSize.y - bottomPanelHeight - 10));
    bool eventPanelVisible = ImGui::BeginChild("EventPanel", ImVec2(windowSize.x - 20, bottomPanelHeight), true);
    if (eventPanelVisible) {
        renderEventLog();
    }
    ImGui::EndChild();
    
    // Main window end
    ImGui::End();
    
    // Popup windows (these handle their own Begin/End)
    if (showingInventory) renderInventoryWindow();
    if (showingStats) renderStatsWindow();
    if (showingPackWindow) renderPackWindow();
    if (showingActionQueueWindow) renderActionQueueWindow();
    if (showingSaveLoadWindow) renderSaveLoadWindow();
}

// Render top bar with basic controls
void Game::renderTopBar() {
    int topBarHeight = 60;
    int leftWidth = 400;      
     static bool showingHelpWindow = false;
    ImGui::SetCursorPos(ImVec2(10, topBarHeight + 10));
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 windowPos = ImGui::GetWindowPos();
    ImVec2 windowSize = ImGui::GetWindowSize();
    
    // Draw top bar background
    drawList->AddRectFilled(windowPos, 
                           ImVec2(windowPos.x + windowSize.x, windowPos.y + 60), 
                           IM_COL32(25, 25, 35, 255));
    
    // Draw border
    drawList->AddLine(ImVec2(windowPos.x, windowPos.y + 60), 
                     ImVec2(windowPos.x + windowSize.x, windowPos.y + 60), 
                     IM_COL32(50, 50, 70, 255), 2.0f);
    
    // Day counter
    ImGui::SetCursorPos(ImVec2(20, 15));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 200, 50, 255));
    ImGui::Text("DAY %d", currentDay);
    ImGui::PopStyleColor();
    
    // Control buttons
    float buttonWidth = 80;
    float buttonSpacing = 10;
    float totalWidth = (buttonWidth + buttonSpacing) * 5;
    float startX = windowSize.x - totalWidth - 20;
    
    
    ImGui::SetCursorPos(ImVec2(startX, 15));
    
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(40, 40, 60, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(60, 60, 90, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(30, 30, 50, 255));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
    
    if (ImGui::Button("STATS", ImVec2(buttonWidth, 30))) {
        showingStats = !showingStats;
    }
     ImGui::SameLine();
    if (ImGui::Button("HELP", ImVec2(buttonWidth, 30))) {
        // Show help window
        showingHelpWindow = !showingHelpWindow;
    }
    
    ImGui::SameLine();
    if (ImGui::Button("ACHIEVEMENTS", ImVec2(buttonWidth, 30))) {
        showingAchievementsWindow = !showingAchievementsWindow;
    }
    
    ImGui::SameLine();
    // Sound toggle button
    std::string soundBtn = soundEnabled ? "SOUND: ON" : "SOUND: OFF";
    if (ImGui::Button(soundBtn.c_str(), ImVec2(buttonWidth, 30))) {
        soundEnabled = !soundEnabled;
        if (soundEnabled) {
            soundSystem.setEnabled(true);
            soundSystem.playHowl();
        } else {
            soundSystem.setEnabled(false);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("PACK", ImVec2(buttonWidth, 30))) {
        showingPackWindow = !showingPackWindow;
    }

    ImGui::SameLine();
    if (ImGui::Button("ACTIONS", ImVec2(buttonWidth, 30))) {
        showingActionQueueWindow = !showingActionQueueWindow;
    }
    
    ImGui::SameLine();
    if (ImGui::Button("INVENTORY", ImVec2(buttonWidth, 30))) {
        showingInventory = !showingInventory;
    }
    
    ImGui::SameLine();
    if (ImGui::Button("SAVE", ImVec2(buttonWidth, 30))) {
        showingSaveLoadWindow = !showingSaveLoadWindow;
    }
    
    ImGui::PopStyleColor(4);
}
// Render scenario panel
void Game::renderScenarioPanel() {
    if (!currentNode) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "ERROR: No scenario available.");
        ImGui::Text("Please restart the game.");
        return;
    }
    
    // Check if this is an ending node
    if (currentNode->isEnding) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 180, 80, 255));
        ImGui::Text("THE END");
        ImGui::Separator();
        ImGui::PopStyleColor();
        
        ImGui::TextWrapped("%s", currentNode->endingText.c_str());
        
        ImGui::Separator();
        ImGui::Spacing();
        
        // Button to go to game over screen
        if (ImGui::Button("View Final Stats", ImVec2(200, 40))) {
            gameEnding = currentNode->endingText;
            currentScreen = GameScreen::GAME_OVER;
        }
        
        return;
    }
    
    // Scenario title
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 180, 80, 255));
    ImGui::SetWindowFontScale(1.2f);
    ImGui::Text("CURRENT SITUATION");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::Separator();
    ImGui::PopStyleColor();
    
    ImGui::Spacing();
    
    // Scenario description
    ImGui::PushTextWrapPos(ImGui::GetContentRegionAvail().x);
    ImGui::TextWrapped("%s", currentNode->scenario.c_str());
    ImGui::PopTextWrapPos();
    
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    // Available choices
    auto availableChoices = decisionTree.getAvailableChoices(currentNode, wolfStats);
    
    if (availableChoices.empty()) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "No valid choices available!");
        ImGui::Text("You don't have enough energy to take any action.");
        ImGui::Spacing();
        
        if (ImGui::Button("Rest and Skip Turn", ImVec2(200, 40))) {
            // Skip turn and restore some energy
            currentDay++;
            wolfStats.energy = std::min(100, wolfStats.energy + 20);
            addEvent("You rested for a day. Energy restored.");
        }
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 220, 100, 255));
        ImGui::SetWindowFontScale(1.1f);
        ImGui::Text("WHAT WILL YOU DO?");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();
        ImGui::Separator();
        ImGui::Spacing();
        
        // Display each choice as a button
        for (size_t i = 0; i < availableChoices.size(); i++) {
            const Choice& choice = availableChoices[i];
            
            ImGui::PushID(static_cast<int>(i));
            
            // Create button label
            std::string buttonLabel = choice.text;
            if (choice.energyCost > 0) {
                buttonLabel += " [Energy: -" + std::to_string(choice.energyCost) + "]";
            }
            
            // Check if disabled due to energy
            bool disabled = (wolfStats.energy < choice.energyCost);
            
            // Button styling
            if (disabled) {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(30, 30, 40, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(30, 30, 40, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(30, 30, 40, 255));
                ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(100, 100, 100, 255));
            } else {
                ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(50, 70, 90, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(70, 90, 120, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(40, 60, 80, 255));
                ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
            }
            
            // Create the button
            bool buttonClicked = false;
            if (disabled) {
                ImGui::BeginDisabled();
            }
            
            if (ImGui::Button(buttonLabel.c_str(), ImVec2(ImGui::GetContentRegionAvail().x - 20, 60))) {
                buttonClicked = true;
            }
            
            if (disabled) {
                ImGui::EndDisabled();
            }
            
            ImGui::PopStyleColor(4);
            
            // Show tooltip on hover
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
                ImGui::BeginTooltip();
                ImGui::PushTextWrapPos(300.0f);
                
                if (disabled) {
                    ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), 
                                      "NOT ENOUGH ENERGY!");
                    ImGui::Text("Need: %d | Have: %d", choice.energyCost, wolfStats.energy);
                    ImGui::Separator();
                }
                
                ImGui::Text("Description:");
                ImGui::TextWrapped("%s", choice.description.c_str());
                
                if (!choice.effects.empty()) {
                    ImGui::Separator();
                    ImGui::Text("Effects:");
                    for (const auto& effect : choice.effects) {
                        std::string statName;
                        ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
                        
                        switch (effect.stat) {
                            case STAT_HEALTH: 
                                statName = "Health"; 
                                color = effect.value > 0 ? ImVec4(0.2f, 0.8f, 0.2f, 1.0f) : ImVec4(0.8f, 0.2f, 0.2f, 1.0f);
                                break;
                            case STAT_HUNGER: 
                                statName = "Hunger"; 
                                color = effect.value < 0 ? ImVec4(0.2f, 0.8f, 0.2f, 1.0f) : ImVec4(0.8f, 0.6f, 0.2f, 1.0f);
                                break;
                            case STAT_ENERGY: 
                                statName = "Energy";
                                color = effect.value > 0 ? ImVec4(0.2f, 0.8f, 0.2f, 1.0f) : ImVec4(0.8f, 0.2f, 0.2f, 1.0f);
                                break;
                            case STAT_REPUTATION: 
                                statName = "Reputation";
                                color = effect.value > 0 ? ImVec4(0.2f, 0.6f, 0.8f, 1.0f) : ImVec4(0.6f, 0.2f, 0.6f, 1.0f);
                                break;
                        }
                        ImGui::TextColored(color, "  %s: %+d", statName.c_str(), effect.value);
                    }
                }
                
                ImGui::PopTextWrapPos();
                ImGui::EndTooltip();
            }
            
            // Handle the button click AFTER rendering
            if (buttonClicked) {
                std::cout << "Choice button clicked: " << i << " - " << choice.text << std::endl;
                makeChoice(static_cast<int>(i));
            }
            
            ImGui::PopID();
            
            // Spacing between buttons
            if (i < availableChoices.size() - 1) {
                ImGui::Spacing();
                ImGui::Spacing();
            }
        }
    }
}

// Render right panel (stats and quick inventory)
void Game::renderRightPanel() {
    // Quick stats display
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(100, 160, 255, 255));
    ImGui::Text("WOLF STATS");
    ImGui::Separator();
    ImGui::PopStyleColor();
    
    float barWidth = ImGui::GetContentRegionAvail().x - 60; // Leave space for text
    
    // Health
    ImGui::Text("Health: ");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(200, 50, 50, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(50, 20, 20, 255));
    ImGui::ProgressBar(wolfStats.health / 100.0f, ImVec2(barWidth, 20), "");
    ImGui::PopStyleColor(2);
    ImGui::SameLine();
    ImGui::Text("%d/100", wolfStats.health);
    
    // Hunger
    ImGui::Text("Hunger: ");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(230, 150, 25, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(60, 40, 10, 255));
    ImGui::ProgressBar(wolfStats.hunger / 100.0f, ImVec2(barWidth, 20), "");
    ImGui::PopStyleColor(2);
    ImGui::SameLine();
    ImGui::Text("%d/100", wolfStats.hunger);
    
    // Energy
    ImGui::Text("Energy: ");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(50, 180, 80, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(20, 50, 20, 255));
    ImGui::ProgressBar(wolfStats.energy / 100.0f, ImVec2(barWidth, 20), "");
    ImGui::PopStyleColor(2);
    ImGui::SameLine();
    ImGui::Text("%d/100", wolfStats.energy);
    
    // Reputation
    ImGui::Text("Reputation: ");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(80, 120, 230, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(20, 30, 60, 255));
    ImGui::ProgressBar(wolfStats.reputation / 100.0f, ImVec2(barWidth, 20), "");
    ImGui::PopStyleColor(2);
    ImGui::SameLine();
    ImGui::Text("%d/100", wolfStats.reputation);
    
    ImGui::Separator();
    
    // Quick inventory
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(200, 150, 50, 255));
    ImGui::Text("QUICK ITEMS");
    ImGui::Separator();
    ImGui::PopStyleColor();
    
    auto items = inventory.getAllItems();
    if (items.empty()) {
        ImGui::Text("No items in inventory.");
    } else {
        for (const auto& item : items) {
            std::string itemLabel = item.name + " x" + std::to_string(item.quantity);
            
            // Button for using item
            ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(60, 40, 20, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(80, 60, 30, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(40, 30, 15, 255));
            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
            
            if (ImGui::Button(itemLabel.c_str(), ImVec2(-1, 30))) {
                useItem(item.name);
            }
            
            ImGui::PopStyleColor(4);
            
            if (ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                // Use the description from InventoryItem
                if (!item.description.empty()) {
                    ImGui::Text("%s", item.description.c_str());
                } else {
                    // Fallback if no description
                    ImGui::Text("%s", item.name.c_str());
                }
                switch (item.type) {
                    case ItemType::FOOD:
                        ImGui::Text("Effect: Reduces hunger by %d", item.effectValue);
                        break;
                    case ItemType::HERB:
                        ImGui::Text("Effect: Increases health by %d", item.effectValue);
                        break;
                    case ItemType::TOOL:
                        ImGui::Text("Effect: Provides utility");
                        break;
                    case ItemType::MAP:
                        ImGui::Text("Effect: Reveals paths");
                        break;
                    default:
                        ImGui::Text("Special item");
                }
                ImGui::EndTooltip();
            }
        }
    }
}

// Render event log
void Game::renderEventLog() {
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(150, 230, 150, 255));
    ImGui::Text("EVENT LOG");
    ImGui::Separator();
    ImGui::PopStyleColor();
    
    ImGui::BeginChild("EventList", ImVec2(0, 0), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
    
    for (const auto& event : eventLog) {
        ImGui::TextWrapped("%s", event.c_str());
        ImGui::Separator();
    }
    
    // Auto-scroll to bottom
    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    
    ImGui::EndChild();
}

// Render inventory window (popup)
void Game::renderInventoryWindow() {
    ImGui::SetNextWindowSize(ImVec2(400, 500), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(20, 20, 30, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(60, 60, 80, 255));
    ImGui::PushStyleColor(ImGuiCol_TitleBg, IM_COL32(40, 40, 60, 255));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, IM_COL32(50, 50, 70, 255));
    
    if (ImGui::Begin("Inventory", &showingInventory, 
                    ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse)) {
        auto items = inventory.getAllItems();
        
        ImGui::Text("Items: %d/%d", inventory.getItemCount(), 10);
        ImGui::Separator();
        
        if (items.empty()) {
            ImGui::Text("Inventory is empty.");
        } else {
            for (size_t i = 0; i < items.size(); i++) {
                const auto& item = items[i];
                
                ImGui::PushID(static_cast<int>(i));
                
                std::string label = item.name + " x" + std::to_string(item.quantity);
                
                // Different colors for different item types
                switch (item.type) {
                    case ItemType::FOOD:
                        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(200, 150, 100, 255));
                        break;
                    case ItemType::HERB:
                        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(100, 200, 100, 255));
                        break;
                    case ItemType::TOOL:
                        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(150, 150, 200, 255));
                        break;
                    default:
                        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(200, 200, 200, 255));
                }
                
                if (ImGui::Selectable(label.c_str())) {
                    useItem(item.name);
                }
                ImGui::PopStyleColor();
                
                if (ImGui::IsItemHovered()) {
                    ImGui::BeginTooltip();
                    // Use the description from InventoryItem
                    if (!item.description.empty()) {
                        ImGui::Text("%s", item.description.c_str());
                    } else {
                        ImGui::Text("%s", item.name.c_str());
                    }
                    ImGui::EndTooltip();
                }
                
                ImGui::PopID();
            }
        }
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            showingInventory = false;
        }
    }
    ImGui::End();
    ImGui::PopStyleColor(4);
}

// Render stats window (popup)
void Game::renderStatsWindow() {
    ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, IM_COL32(20, 20, 30, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(60, 60, 80, 255));
    ImGui::PushStyleColor(ImGuiCol_TitleBg, IM_COL32(40, 40, 60, 255));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, IM_COL32(50, 50, 70, 255));
    
    if (ImGui::Begin("Detailed Statistics", &showingStats, 
                    ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse)) {
        ImGui::Text("Day: %d", currentDay);
        ImGui::Separator();
        
        // Health status
        ImGui::Text("Health: %d/100", wolfStats.health);
        if (wolfStats.health > 70) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "(Healthy)");
        } else if (wolfStats.health > 30) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "(Injured)");
        } else {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "(Critical!)");
        }
        
        // Hunger status
        ImGui::Text("Hunger: %d/100", wolfStats.hunger);
        if (wolfStats.hunger < 30) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "(Full)");
        } else if (wolfStats.hunger < 70) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "(Hungry)");
        } else {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "(Starving!)");
        }
        
        // Energy status
        ImGui::Text("Energy: %d/100", wolfStats.energy);
        if (wolfStats.energy > 50) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "(Energetic)");
        } else if (wolfStats.energy > 20) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "(Tired)");
        } else {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "(Exhausted!)");
        }
        
        // Reputation status
        ImGui::Text("Reputation: %d/100", wolfStats.reputation);
        if (wolfStats.reputation > 70) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "(Respected)");
        } else if (wolfStats.reputation > 30) {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.2f, 1.0f), "(Neutral)");
        } else {
            ImGui::SameLine(); ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "(Feared)");
        }
        
        ImGui::Separator();
        ImGui::Text("Game Progress:");
        
        float dayProgress = std::min(1.0f, currentDay / 30.0f);
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, IM_COL32(80, 120, 200, 255));
        ImGui::ProgressBar(dayProgress, ImVec2(-1, 20), 
                          ("Day " + std::to_string(currentDay) + "/30").c_str());
        ImGui::PopStyleColor();
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            showingStats = false;
        }
    }
    ImGui::End();
    ImGui::PopStyleColor(4);
}

// Render game over screen
void Game::renderGameOver() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    
    ImGui::Begin("Game Over", nullptr, 
        ImGuiWindowFlags_NoDecoration | 
        ImGuiWindowFlags_NoMove | 
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoBackground);
    
    // Background
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 windowPos = ImGui::GetWindowPos();
    ImVec2 windowSize = ImGui::GetWindowSize();
    drawList->AddRectFilled(windowPos, 
                           ImVec2(windowPos.x + windowSize.x, windowPos.y + windowSize.y), 
                           IM_COL32(10, 5, 10, 255));
    
    // Calculate center
    float centerX = windowSize.x * 0.5f;
    
    // Game Over title
    ImGui::SetCursorPosY(80);
    ImGui::SetCursorPosX(centerX - ImGui::CalcTextSize("GAME OVER").x * 2.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 50, 50, 255));
    ImGui::SetWindowFontScale(3.0f);
    ImGui::Text("GAME OVER");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();
    
    // Ending text
    ImGui::SetCursorPosY(180);
    ImGui::SetCursorPosX(centerX - 300);
    ImGui::PushTextWrapPos(centerX + 300);
    ImGui::TextWrapped("%s", gameEnding.c_str());
    ImGui::PopTextWrapPos();
    
    // Stats summary
    ImGui::SetCursorPosY(350);
    ImGui::SetCursorPosX(centerX - 150);
    
    ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(30, 20, 30, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(60, 40, 60, 255));
    ImGui::BeginChild("StatsSummary", ImVec2(300, 180), true);
    
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(220, 180, 220, 255));
    ImGui::Text("FINAL STATISTICS");
    ImGui::PopStyleColor();
    ImGui::Separator();
    
    ImGui::Text("Days Survived: %d", currentDay);
    ImGui::Text("Final Health: %d/100", wolfStats.health);
    ImGui::Text("Final Hunger: %d/100", wolfStats.hunger);
    ImGui::Text("Final Energy: %d/100", wolfStats.energy);
    ImGui::Text("Final Reputation: %d/100", wolfStats.reputation);
    ImGui::Text("Items Collected: %d", inventory.getItemCount());
    
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    
    // Buttons
    ImGui::SetCursorPosY(550);
    ImGui::SetCursorPosX(centerX - 100);
    
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(40, 60, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(60, 90, 60, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(30, 50, 30, 255));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
    
    if (ImGui::Button("NEW GAME", ImVec2(200, 50))) {
        startNewGame();
    }
    ImGui::PopStyleColor(4);
    
    ImGui::SetCursorPosY(610);
    ImGui::SetCursorPosX(centerX - 100);
    
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(60, 40, 60, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(90, 60, 90, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(50, 30, 50, 255));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 255, 255));
    
    if (ImGui::Button("MAIN MENU", ImVec2(200, 50))) {
        currentScreen = GameScreen::MAIN_MENU;
    }
    ImGui::PopStyleColor(4);
    
    ImGui::End();
}
void Game::renderPackWindow() {
    ImGui::SetNextWindowSize(ImVec2(500, 400), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    if (ImGui::Begin("Wolf Pack Management", &showingPackWindow, 
                    ImGuiWindowFlags_AlwaysAutoResize)) {
        
        auto members = wolfPack.getAllMembers();
        
        ImGui::Text("Pack Size: %d/%d", wolfPack.getPackSize(), 8);
        ImGui::Separator();
        
        if (members.empty()) {
            ImGui::Text("You are alone. Recruit wolves to form a pack.");
        } else {
            // Display pack members
            for (const auto& member : members) {
                ImGui::PushID(member.name.c_str());
                
                std::string roleStr;
                switch (member.role) {
                    case WolfRole::ALPHA: roleStr = "Alpha"; break;
                    case WolfRole::HUNTER: roleStr = "Hunter"; break;
                    case WolfRole::SCOUT: roleStr = "Scout"; break;
                    case WolfRole::GUARD: roleStr = "Guard"; break;
                    case WolfRole::OMEGA: roleStr = "Omega"; break;
                }
                
                ImGui::Text("%s - %s", member.name.c_str(), roleStr.c_str());
                ImGui::SameLine(200);
                ImGui::Text("Loyalty: %d", member.loyalty);
                
                ImGui::SameLine(300);
                if (member.role != WolfRole::ALPHA && ImGui::Button("Dismiss")) {
                    wolfPack.removeMember(member.name);
                    addEvent("Dismissed " + member.name + " from the pack.");
                }
                
                ImGui::PopID();
            }
            
            ImGui::Separator();
            ImGui::Text("Pack Benefits:");
            ImGui::Text("- Hunting Bonus: +%d%%", wolfPack.getHuntingBonus());
            ImGui::Text("- Defense Bonus: +%d%%", wolfPack.getDefenseBonus());
            ImGui::Text("- Daily Food Required: %d", wolfPack.getFoodRequirement());
        }
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            showingPackWindow = false;
        }
    }
    ImGui::End();
}

void Game::renderActionQueueWindow() {
    ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    if (ImGui::Begin("Action Queue", &showingActionQueueWindow)) {
        
        auto status = actionQueue.getQueueStatus();
        
        ImGui::Text("Current Actions:");
        ImGui::Separator();
        
        for (const auto& line : status) {
            ImGui::Text("%s", line.c_str());
        }
        
        ImGui::Separator();
        ImGui::Text("Available Actions:");
        
        if (ImGui::Button("Start Hunt (4 turns)")) {
            startHunt();
        }
        ImGui::SameLine();
        if (ImGui::Button("Scout Area (3 turns)")) {
            startScout();
        }
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            showingActionQueueWindow = false;
        }
    }
    ImGui::End();
}

void Game::renderSaveLoadWindow() {
    ImGui::SetNextWindowSize(ImVec2(500, 400), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    static bool showSave = true;
    static bool showLoad = false;
    
    if (ImGui::Begin("Save/Load Game", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        
        // Tabs for Save/Load
        if (ImGui::BeginTabBar("SaveLoadTabs")) {
            
            // Save Tab
            if (ImGui::BeginTabItem("Save Game")) {
                auto slots = saveSystem.getSaveSlots();
                
                ImGui::Text("Save to Slot:");
                ImGui::Separator();
                
                static char saveName[64] = "";
                ImGui::InputText("Save Name", saveName, sizeof(saveName));
                
                for (const auto& slot : slots) {
                    std::string buttonLabel = "Slot " + std::to_string(slot.slotNumber);
                    if (!slot.isEmpty) {
                        buttonLabel += " - " + slot.saveName;
                        ImGui::SameLine(200);
                        ImGui::Text("Day %d", slot.day);
                    }
                    
                    if (ImGui::Button(buttonLabel.c_str(), ImVec2(200, 40))) {
                        std::string name = strlen(saveName) > 0 ? saveName : 
                                          "Day " + std::to_string(currentDay);
                        if (saveGame(slot.slotNumber, name)) {
                            addEvent("Game saved to slot " + std::to_string(slot.slotNumber));
                            ImGui::CloseCurrentPopup();
                        }
                    }
                    ImGui::Spacing();
                }
                
                ImGui::Separator();
                if (ImGui::Button("Auto Save")) {
                    autoSave();
                    addEvent("Game auto-saved.");
                }
                
                ImGui::EndTabItem();
            }
            
            // Load Tab
            if (ImGui::BeginTabItem("Load Game")) {
                auto slots = saveSystem.getSaveSlots();
                
                ImGui::Text("Load from Slot:");
                ImGui::Separator();
                
                for (const auto& slot : slots) {
                    if (!slot.isEmpty) {
                        std::string buttonLabel = "Slot " + std::to_string(slot.slotNumber) + 
                                                 " - " + slot.saveName;
                        
                        if (ImGui::Button(buttonLabel.c_str(), ImVec2(300, 40))) {
                            if (loadGame(slot.slotNumber)) {
                                currentScreen = GameScreen::PLAYING;
                                ImGui::CloseCurrentPopup();
                            }
                        }
                        
                        ImGui::SameLine(350);
                        ImGui::Text("Day %d", slot.day);
                        
                        // Delete button
                        ImGui::SameLine(420);
                        if (ImGui::Button(("Delete##" + std::to_string(slot.slotNumber)).c_str())) {
                            saveSystem.deleteSlot(slot.slotNumber);
                        }
                        
                        ImGui::Spacing();
                    }
                }
                
                ImGui::Separator();
                if (ImGui::Button("Load Auto Save")) {
                    if (loadAutoSave()) {
                        currentScreen = GameScreen::PLAYING;
                        ImGui::CloseCurrentPopup();
                    }
                }
                
                ImGui::EndTabItem();
            }
            
            ImGui::EndTabBar();
        }
        
        ImGui::Separator();
        if (ImGui::Button("Close", ImVec2(100, 30))) {
            // Close window
        }
    }
    ImGui::End();
}
// Pack management

bool Game::hasWolfInPack(const std::string& name) {
    // Assuming Pack class has getMember() method
    return wolfPack.getMember(name) != nullptr;
}
void Game::feedPack() {
    if (wolfPack.getPackSize() > 0) {
        int foodRequired = wolfPack.getFoodRequirement();
        
        // Check if we have enough food in inventory
        int availableFood = 0;
        auto items = inventory.getAllItems();
        for (const auto& item : items) {
            if (item.type == ItemType::FOOD) {
                availableFood += item.quantity * item.effectValue;
            }
        }
        
        if (availableFood >= foodRequired) {
            // Use food from inventory
            for (auto& item : items) {
                if (item.type == ItemType::FOOD && foodRequired > 0) {
                    int foodToUse = std::min(foodRequired, item.effectValue);
                    int& effect = foodToUse; // dummy variable for useItem
                    inventory.useItem(item.name, effect);
                    foodRequired -= foodToUse;
                }
            }
            updatePackLoyalty(3);
            addEvent("Pack is well-fed!");
        } else {
            // Not enough food, pack goes hungry
            wolfStats.hunger += foodRequired;
            updatePackLoyalty(-5);
            addEvent("Not enough food for the pack! Loyalty decreases.");
        }
    }
}
bool Game::recruitWolf(const std::string& name, WolfRole role, int strength, int huntingSkill) {
    if (wolfStats.reputation < 30) {
        addEvent("Reputation too low to recruit wolves.");
        return false;
    }
    
    if (wolfPack.isFull()) {
        addEvent("Pack is at maximum size!");
        return false;
    }
    
    if (wolfPack.addMember(name, role, strength, huntingSkill)) {
        addEvent("Recruited " + name + " to the pack!");
        wolfStats.reputation += 5;
        return true;
    }
    
    return false;
}

void Game::updatePackLoyalty(int change) {
    wolfPack.updateAllLoyalty(change);
    if (change < 0) {
        addEvent("Pack loyalty decreased.");
    } else if (change > 0) {
        addEvent("Pack loyalty increased.");
    }
}

void Game::processPackChallenges() {
    if (wolfPack.checkAlphaChallenge()) {
        addEvent("A pack member challenges your leadership!");
        
        // 50% chance of winning challenge
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 100);
        
        if (wolfStats.reputation > 60 && dis(gen) > 50) {
            addEvent("You successfully defend your alpha position!");
            wolfStats.reputation += 10;
        } else {
            addEvent("You lose the challenge and are exiled from the pack!");
            wolfPack.clear();
            wolfStats.reputation -= 20;
            wolfStats.health -= 30;
        }
    }
}
// Action management
void Game::startHunt() {
    GameAction huntAction = ActionQueue::createHuntAction();
    if (actionQueue.addAction(huntAction)) {
        addEvent("Started hunting... (4 turns)");
        wolfStats.energy -= 15;
        soundSystem.playHunt();
    } else {
        addEvent("Action queue is full!");
    }
}

void Game::processActionQueue() {
    bool success = false;
    if (actionQueue.hasCurrentAction()) {
        actionQueue.processTurn();
        
        GameAction* current = actionQueue.getCurrentAction();
        if (current && current->isComplete()) {
            // Apply results based on action type
            switch (current->type) {
                case ActionType::HUNT: {
                    // Hunting success based on stats and pack bonus
                    int successChance = 60 + wolfPack.getHuntingBonus();
                    std::random_device rd;
                    std::mt19937 gen(rd());
                    std::uniform_int_distribution<> dis(1, 100);
                    
                    if (dis(gen) <= successChance) {
                        int foodAmount = 30 + (wolfPack.getHuntingBonus() / 2);
                        wolfStats.hunger = std::max(0, wolfStats.hunger - foodAmount);
                        addEvent("Hunt successful! Found " + std::to_string(foodAmount) + " food.");
                    } else {
                        addEvent("Hunt failed. No prey found.");
                    }
                    if (success) {
                    achievementSystem.onHuntSuccess();
                    soundSystem.playEat();
                }
                    break;
                }
                    
                case ActionType::TRAVEL:
                    addEvent("Reached destination.");
                    break;
                    
                case ActionType::SCOUT:
                    addEvent("Scouting complete. Area is safe.");
                    break;
                    
                case ActionType::REST:
                    wolfStats.energy = std::min(100, wolfStats.energy + 30);
                    addEvent("Fully rested. Energy restored.");
                    break;
                    
                default:
                    break;
            }
            actionQueue.completeCurrent();
        }
    }
}

// Save/Load system
bool Game::saveGame(int slot, const std::string& saveName) {
    GameSaveData saveData;
    
    // Populate save data
    saveData.wolfStats = wolfStats;
    saveData.currentDay = currentDay;
    saveData.currentNodeId = currentNode ? currentNode->id : 1;
    saveData.inventoryItems = inventory.getAllItems();
    saveData.packMembers = wolfPack.getAllMembers();
    saveData.eventLog = eventLog;
    saveData.saveName = saveName.empty() ? "Day " + std::to_string(currentDay) : saveName;
    
    return saveSystem.saveToSlot(slot, saveData);
}

bool Game::loadGame(int slot) {
    GameSaveData saveData;
    if (!saveSystem.loadFromSlot(slot, saveData)) {
        return false;
    }
    
    // Restore game state
    wolfStats = saveData.wolfStats;
    currentDay = saveData.currentDay;
    
    // Restore inventory
    inventory.clear();
    for (const auto& item : saveData.inventoryItems) {
        inventory.addItem(item);
    }
    
    // Restore pack
    wolfPack.clear();
    for (const auto& member : saveData.packMembers) {
        // Simplified - would need proper constructor
    }
    
    // Restore event log
    eventLog = saveData.eventLog;
    
    // Find current node
    currentNode = decisionTree.getNodeById(saveData.currentNodeId);
    if (!currentNode) {
        currentNode = decisionTree.getStartNode();
    }
    
    addEvent("Game loaded from save slot " + std::to_string(slot));
    return true;
}
// Auto-save game
bool Game::autoSave() {
    GameSaveData saveData;
    
    // Populate save data
    saveData.wolfStats = wolfStats;
    saveData.currentDay = currentDay;
    saveData.currentNodeId = currentNode ? currentNode->id : 1;
    saveData.inventoryItems = inventory.getAllItems();
    saveData.packMembers = wolfPack.getAllMembers();
    saveData.eventLog = eventLog;
    saveData.saveName = "AutoSave Day " + std::to_string(currentDay);
    
    return saveSystem.autoSave(saveData);
}
bool Game::loadAutoSave() {
    GameSaveData saveData;
    if (!saveSystem.loadAutoSave(saveData)) {
        addEvent("No auto-save found.");
        return false;
    }
    
    // Restore game state
    wolfStats = saveData.wolfStats;
    currentDay = saveData.currentDay;
    
    // Restore inventory
    inventory.clear();
    for (const auto& item : saveData.inventoryItems) {
        inventory.addItem(item);
    }
    
    // Restore event log
    eventLog = saveData.eventLog;
    
    // Find current node
    currentNode = decisionTree.getNodeById(saveData.currentNodeId);
    if (!currentNode) {
        currentNode = decisionTree.getStartNode();
    }
    
    addEvent("Game loaded from auto-save.");
    return true;
}