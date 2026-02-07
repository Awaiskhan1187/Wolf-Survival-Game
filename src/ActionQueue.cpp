// src/ActionQueue.cpp - FIXED VERSION
#include "ActionQueue.h"
#include <iostream>

bool ActionQueue::addAction(const GameAction& action) {
    if (isFull()) {
        return false;
    }
    
    actionQueue.push(action);
    return true;
}

void ActionQueue::processTurn() {
    if (!hasCurrentAction() && !actionQueue.empty()) {
        currentAction = std::make_unique<GameAction>(actionQueue.front());
        actionQueue.pop();
    }
    
    if (currentAction) {
        currentAction->advance();
        if (currentAction->isComplete()) {
            currentAction.reset(); // FIXED: Use reset() instead of delete
            
            // Get next action if available
            if (!actionQueue.empty()) {
                currentAction = std::make_unique<GameAction>(actionQueue.front());
                actionQueue.pop();
            }
        }
    }
}

void ActionQueue::completeCurrent() {
    if (currentAction) {
        currentAction.reset(); // FIXED: Use reset() instead of delete
        
        if (!actionQueue.empty()) {
            currentAction = std::make_unique<GameAction>(actionQueue.front());
            actionQueue.pop();
        }
    }
}

GameAction ActionQueue::createHuntAction() {
    std::vector<std::string> stages = {
        "Tracking prey...",
        "Closing in...",
        "Final chase...",
        "Making the kill..."
    };
    return GameAction(ActionType::HUNT, "Hunting for food", 4, stages);
}

GameAction ActionQueue::createTravelAction(const std::string& destination) {
    std::vector<std::string> stages = {
        "Preparing to travel...",
        "Moving through forest...",
        "Navigating terrain...",
        "Arriving at " + destination + "..."
    };
    return GameAction(ActionType::TRAVEL, "Traveling to " + destination, 3, stages);
}

GameAction ActionQueue::createScoutAction() {
    std::vector<std::string> stages = {
        "Searching area...",
        "Checking for threats...",
        "Marking territory..."
    };
    return GameAction(ActionType::SCOUT, "Scouting area", 3, stages);
}

GameAction ActionQueue::createRestAction(int duration) {
    return GameAction(ActionType::REST, "Resting", duration);
}

void ActionQueue::displayQueue() const {
    std::cout << "\n=== ACTION QUEUE ===\n";
    
    if (!hasCurrentAction() && actionQueue.empty()) {
        std::cout << "No actions in progress.\n";
        return;
    }
    
    if (currentAction) {
        std::cout << "Current: " << currentAction->description 
                  << " (" << currentAction->progress << "%)\n";
        std::cout << "  Stage: " << currentAction->getCurrentStage() << "\n";
    }
    
    if (!actionQueue.empty()) {
        std::cout << "\nQueued Actions:\n";
        std::queue<GameAction> tempQueue = actionQueue;
        int index = 1;
        
        while (!tempQueue.empty()) {
            std::cout << index << ". " << tempQueue.front().description 
                      << " (" << tempQueue.front().duration << " turns)\n";
            tempQueue.pop();
            index++;
        }
    }
    
    std::cout << "===================\n";
}

std::vector<std::string> ActionQueue::getQueueStatus() const {
    std::vector<std::string> status;
    
    if (currentAction) {
        status.push_back("Current: " + currentAction->getCurrentStage() + 
                        " (" + std::to_string(currentAction->progress) + "%)");
    }
    
    std::queue<GameAction> tempQueue = actionQueue;
    int index = 1;
    while (!tempQueue.empty()) {
        status.push_back("Queued " + std::to_string(index) + ": " + 
                        tempQueue.front().description);
        tempQueue.pop();
        index++;
    }
    
    if (status.empty()) {
        status.push_back("No actions in progress");
    }
    
    return status;
}

void ActionQueue::clear() {
    while (!actionQueue.empty()) {
        actionQueue.pop();
    }
    currentAction.reset(); // FIXED: Use reset() instead of delete
}