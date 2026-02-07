// src/EventSystem.cpp
#include "EventSystem.h"
#include <ctime>
#include <random>

EventSystem::EventSystem() : rng(std::random_device{}()) {}

void EventSystem::initialize() {
    // Clear existing events
    while (!eventQueue.empty()) eventQueue.pop();
    allEvents.clear();
    
    // Critical events (Priority 1)
    allEvents.push_back(GameEvent(
        "Bear Attack",
        "A massive bear charges from the bushes!",
        1,
        {StatEffect(STAT_HEALTH, -40), StatEffect(STAT_ENERGY, -20)},
        10
    ));
    
    allEvents.push_back(GameEvent(
        "Hunter Encounter",
        "You smell humans! Hunters with rifles are nearby!",
        1,
        {StatEffect(STAT_HEALTH, -50), StatEffect(STAT_REPUTATION, -10)},
        8
    ));
    
    allEvents.push_back(GameEvent(
        "Pack Betrayal",
        "A pack member challenges your leadership!",
        1,
        {StatEffect(STAT_HEALTH, -30), StatEffect(STAT_REPUTATION, -20)},
        5
    ));
    
    // Urgent events (Priority 2)
    allEvents.push_back(GameEvent(
        "Severe Injury",
        "An old wound has become infected!",
        2,
        {StatEffect(STAT_HEALTH, -20)},
        15
    ));
    
    allEvents.push_back(GameEvent(
        "Extreme Hunger",
        "You're so hungry you can barely stand!",
        2,
        {StatEffect(STAT_HUNGER, 20), StatEffect(STAT_ENERGY, -30)},
        20
    ));
    
    allEvents.push_back(GameEvent(
        "Blizzard",
        "A sudden blizzard reduces visibility to zero!",
        2,
        {StatEffect(STAT_HEALTH, -10), StatEffect(STAT_ENERGY, -15)},
        12
    ));
    
    // Normal events (Priority 3)
    allEvents.push_back(GameEvent(
        "Found Food",
        "You stumble upon a rabbit caught in brambles!",
        3,
        {StatEffect(STAT_HUNGER, -15)},
        25
    ));
    
    allEvents.push_back(GameEvent(
        "Herb Discovery",
        "You find healing herbs growing nearby!",
        3,
        {StatEffect(STAT_HEALTH, 10)},
        20
    ));
    
    allEvents.push_back(GameEvent(
        "Safe Shelter",
        "You discover a perfect, well-hidden den!",
        3,
        {StatEffect(STAT_ENERGY, 20)},
        15
    ));
    
    allEvents.push_back(GameEvent(
        "Friendly Wolves",
        "You encounter non-hostile wolves!",
        3,
        {StatEffect(STAT_REPUTATION, 15)},
        10
    ));
    
    allEvents.push_back(GameEvent(
        "Territory Marked",
        "You successfully mark new territory!",
        3,
        {StatEffect(STAT_REPUTATION, 10)},
        18
    ));
}

void EventSystem::addEvent(const GameEvent& event) {
    eventQueue.push(event);
}

GameEvent EventSystem::getNextEvent() {
    if (eventQueue.empty()) {
        return GameEvent("No Event", "", 3, {}, 0);
    }
    
    GameEvent next = eventQueue.top();
    eventQueue.pop();
    return next;
}

GameEvent EventSystem::getRandomEvent() const {
    if (allEvents.empty()) {
        return GameEvent("No Events", "", 3, {}, 0);
    }
    
    // Weighted random selection based on probability
    int totalWeight = 0;
    for (const auto& event : allEvents) {
        totalWeight += event.probability;
    }
    
    std::uniform_int_distribution<> dist(0, totalWeight - 1);
    int randomValue = dist(rng);
    int cumulative = 0;
    
    for (const auto& event : allEvents) {
        cumulative += event.probability;
        if (randomValue < cumulative) {
            return event;
        }
    }
    
    return allEvents.back();
}

GameEvent EventSystem::generateWeatherEvent() {
    std::vector<std::string> weathers = {
        "A light snow begins to fall...",
        "The sun breaks through the clouds!",
        "Fog rolls in, limiting visibility.",
        "A cold wind picks up, chilling you to the bone.",
        "The weather is calm and clear."
    };
    
    std::vector<std::vector<StatEffect>> effects = {
        {StatEffect(STAT_ENERGY, -5)},
        {StatEffect(STAT_ENERGY, 5)},
        {StatEffect(STAT_HEALTH, -3)},
        {StatEffect(STAT_HEALTH, -5)},
        {}
    };
    
    std::uniform_int_distribution<> dist(0, weathers.size() - 1);
    int index = dist(rng);
    
    return GameEvent("Weather Change", weathers[index], 3, effects[index], 100);
}

GameEvent EventSystem::generateThreatEvent() {
    std::vector<GameEvent> threats = {
        GameEvent("Wolf Howls", "You hear aggressive howls nearby...", 2, 
                  {StatEffect(STAT_REPUTATION, -5)}, 30),
        GameEvent("Strange Sounds", "Unidentifiable sounds in the darkness...", 2, 
                  {StatEffect(STAT_ENERGY, -10)}, 25),
        GameEvent("Predator Scent", "You smell a large predator's territory!", 2, 
                  {StatEffect(STAT_HUNGER, 5)}, 20)
    };
    
    std::uniform_int_distribution<> dist(0, threats.size() - 1);
    return threats[dist(rng)];
}

GameEvent EventSystem::generateOpportunityEvent() {
    std::vector<GameEvent> opportunities = {
        GameEvent("Abandoned Kill", "You find a recent kill, partially eaten!", 3, 
                  {StatEffect(STAT_HUNGER, -20)}, 20),
        GameEvent("Shelter Found", "A perfect cave for resting!", 3, 
                  {StatEffect(STAT_ENERGY, 15)}, 25),
        GameEvent("Herb Patch", "Medicinal herbs grow here!", 3, 
                  {StatEffect(STAT_HEALTH, 15)}, 20)
    };
    
    std::uniform_int_distribution<> dist(0, opportunities.size() - 1);
    return opportunities[dist(rng)];
}