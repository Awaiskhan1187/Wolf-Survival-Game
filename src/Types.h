// src/Types.h
#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include <climits>

// Forward declarations
struct WolfStats;

// Stat types
enum StatType { 
    STAT_HEALTH, 
    STAT_HUNGER, 
    STAT_ENERGY, 
    STAT_REPUTATION 
};

// Stat effect structure
struct StatEffect {
    StatType type;
    int value;
    
    StatEffect(StatType t, int v) : type(t), value(v) {}
};

// Wolf statistics
struct WolfStats {
    int health = 100;
    int hunger = 30;
    int energy = 80;
    int reputation = 50;
    int day = 1;
    
    WolfStats() = default;
    
    WolfStats(int h, int hu, int e, int r, int d) 
        : health(h), hunger(hu), energy(e), reputation(r), day(d) {}
    
    bool isAlive() const {
        return health > 0 && hunger < 100;
    }
    
    void update() {
        hunger += 3;
        if (hunger > 80) health -= 5;
        energy = std::max(0, energy - 2);
        
        // Clamp values
        if (health > 100) health = 100;
        if (health < 0) health = 0;
        if (hunger > 100) hunger = 100;
        if (hunger < 0) hunger = 0;
        if (energy > 100) energy = 100;
        if (energy < 0) energy = 0;
        if (reputation > 100) reputation = 100;
        if (reputation < 0) reputation = 0;
    }
};

#endif