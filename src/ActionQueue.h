// src/ActionQueue.h - FIXED VERSION
#ifndef ACTIONQUEUE_H
#define ACTIONQUEUE_H

#include <string>
#include <vector>
#include <queue>
#include <memory>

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
    int duration;
    int progress;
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
    std::unique_ptr<GameAction> currentAction; // FIXED: Use unique_ptr
    const int MAX_QUEUE_SIZE = 5;
    
public:
    ActionQueue() : currentAction(nullptr) {}
    
    // Rule of 5 for proper resource management
    ~ActionQueue() = default;
    ActionQueue(const ActionQueue&) = delete;
    ActionQueue& operator=(const ActionQueue&) = delete;
    ActionQueue(ActionQueue&&) = default;
    ActionQueue& operator=(ActionQueue&&) = default;
    
    bool addAction(const GameAction& action);
    void processTurn();
    void completeCurrent();
    
    // Getters
    GameAction* getCurrentAction() { return currentAction.get(); }
    const GameAction* getCurrentAction() const { return currentAction.get(); }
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