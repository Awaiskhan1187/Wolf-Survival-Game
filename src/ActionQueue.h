// src/ActionQueue.h
#ifndef ACTIONQUEUE_H
#define ACTIONQUEUE_H

#include <string>
#include <vector>
#include <queue>

enum class ActionType {
    HUNT,
    TRAVEL,
    SCOUT,
    REST,
    GUARD
};

struct GameAction {
    ActionType type;
    std::string description;
    int duration; // Turns remaining
    int progress; // Progress so far (0-100)
    std::vector<std::string> stages;
    
    GameAction(ActionType t, const std::string& desc, int dur, 
               const std::vector<std::string>& stgs = {})
        : type(t), description(desc), duration(dur), progress(0), stages(stgs) {}
    
    void advance() {
        if (duration > 0) {
            duration--;
            progress = 100 - ((duration * 100) / (duration + 1));
        }
    }
    
    bool isComplete() const { return duration <= 0; }
    
    std::string getCurrentStage() const {
        if (stages.empty()) return description;
        int stageIndex = stages.size() - duration;
        if (stageIndex >= 0 && stageIndex < (int)stages.size()) {
            return stages[stageIndex];
        }
        return "Completed";
    }
};

class ActionQueue {
private:
    std::queue<GameAction> actionQueue;
    GameAction* currentAction;
    const int MAX_QUEUE_SIZE = 5;
    
public:
    ActionQueue() : currentAction(nullptr) {}
    
    bool addAction(const GameAction& action);
    void processTurn(); // Advance current action
    void completeCurrent(); // Mark current as complete
    
    // Getters
    GameAction* getCurrentAction() { return currentAction; }
    bool hasCurrentAction() const { return currentAction != nullptr; }
    bool isEmpty() const { return actionQueue.empty() && !hasCurrentAction(); }
    bool isFull() const { return actionQueue.size() >= MAX_QUEUE_SIZE; }
    int getQueueSize() const { return actionQueue.size() + (hasCurrentAction() ? 1 : 0); }
    
    // Factory methods for common actions
    static GameAction createHuntAction();
    static GameAction createTravelAction(const std::string& destination);
    static GameAction createScoutAction();
    static GameAction createRestAction(int duration);
    
    // Display
    void displayQueue() const;
    std::vector<std::string> getQueueStatus() const;
    
    // Save/Load
    void clear();
};

#endif