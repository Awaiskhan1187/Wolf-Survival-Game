// src/GameState.h
#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "DecisionTree.h"
#include "Inventory.h"
#include "Types.h"
#include <vector>
#include <stack>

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
            // Remove oldest if we exceed limit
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

#endif