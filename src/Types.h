// src/Types.h
#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>

// Stat types enum
enum StatType {
    STAT_HEALTH,
    STAT_HUNGER,
    STAT_ENERGY,
    STAT_REPUTATION
};

// Stat effect structure
struct StatEffect {
    StatType stat;
    int value;
    
    StatEffect(StatType s, int v) : stat(s), value(v) {}
};

// Wolf stats structure
struct WolfStats {
    int health;
    int hunger;
    int energy;
    int reputation;
    
    WolfStats() : health(100), hunger(50), energy(100), reputation(50) {}
    
    void applyEffect(const StatEffect& effect) {
        switch (effect.stat) {
            case STAT_HEALTH:
                health += effect.value;
                if (health > 100) health = 100;
                if (health < 0) health = 0;
                break;
            case STAT_HUNGER:
                hunger += effect.value;
                if (hunger > 100) hunger = 100;
                if (hunger < 0) hunger = 0;
                break;
            case STAT_ENERGY:
                energy += effect.value;
                if (energy > 100) energy = 100;
                if (energy < 0) energy = 0;
                break;
            case STAT_REPUTATION:
                reputation += effect.value;
                if (reputation > 100) reputation = 100;
                if (reputation < 0) reputation = 0;
                break;
        }
    }
    
    void applyEffects(const std::vector<StatEffect>& effects) {
        for (const auto& effect : effects) {
            applyEffect(effect);
        }
    }
    
    bool isDead() const { return health <= 0; }
    bool isStarving() const { return hunger >= 90; }
    bool isExhausted() const { return energy <= 10; }
    bool isHealthy() const { return health >= 80 && hunger <= 30 && energy >= 50; }
};

#endif
