// src/EventSystem.h
#ifndef EVENTSYSTEM_H
#define EVENTSYSTEM_H

#include "Types.h"
#include <string>
#include <vector>
#include <queue>
#include <functional>
#include <random>

struct GameEvent {
    std::string name;
    std::string description;
    int priority; // 1=Critical, 2=Urgent, 3=Normal
    std::vector<StatEffect> effects;
    int probability; // 0-100%
    
    GameEvent(const std::string& n, const std::string& d, int p, 
              const std::vector<StatEffect>& e, int prob)
        : name(n), description(d), priority(p), effects(e), probability(prob) {}
    
    // For priority queue (min-heap based on priority)
    bool operator>(const GameEvent& other) const {
        return priority > other.priority;
    }
};

class EventSystem {
private:
    std::priority_queue<GameEvent, std::vector<GameEvent>, std::greater<GameEvent>> eventQueue;
    std::vector<GameEvent> allEvents;
    mutable std::mt19937 rng;
    
public:
    EventSystem();
    
    void initialize();
    void addEvent(const GameEvent& event);
    GameEvent getNextEvent();
    GameEvent getRandomEvent() const;
    bool hasEvents() const { return !eventQueue.empty(); }
    
    // Event generators
    GameEvent generateWeatherEvent();
    GameEvent generateThreatEvent();
    GameEvent generateOpportunityEvent();
};

#endif