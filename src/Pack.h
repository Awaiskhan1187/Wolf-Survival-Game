// src/Pack.h
#ifndef PACK_H
#define PACK_H

#include <string>
#include <vector>
#include <iostream>

enum class WolfRole {
    ALPHA,
    HUNTER,
    SCOUT,
    GUARD,
    OMEGA
};

struct PackMember {
    std::string name;
    WolfRole role;
    int loyalty;  // 0-100
    int strength; // 0-100
    int huntingSkill; // 0-100
    PackMember* next;
    
    PackMember(const std::string& n, WolfRole r, int s, int h)
        : name(n), role(r), loyalty(70), strength(s), huntingSkill(h), next(nullptr) {}
    
    void updateLoyalty(int change) {
        loyalty += change;
        if (loyalty > 100) loyalty = 100;
        if (loyalty < 0) loyalty = 0;
    }
};

class WolfPack {
private:
    PackMember* head;
    int packSize;
    const int MAX_PACK_SIZE = 8;
    
    PackMember* findMember(const std::string& name);
    
public:
    WolfPack();
    ~WolfPack();
    
    bool addMember(const std::string& name, WolfRole role, int strength, int huntingSkill);
    bool removeMember(const std::string& name);
    PackMember* getMember(const std::string& name);
    
    // Pack benefits
    int getHuntingBonus() const;  // Increased success rate
    int getDefenseBonus() const;  // Protection from threats
    int getFoodRequirement() const; // Food needed per day
    
    void updateAllLoyalty(int change); // After feeding, events, etc
    
    // Pack challenges
    bool checkAlphaChallenge() const; // Random chance of challenge
    void processChallenge(); // Handle alpha challenge
    
    // Display
    void displayPack() const;
    std::vector<PackMember> getAllMembers() const;
    
    int getSize() const { return packSize; }
    bool isFull() const { return packSize >= MAX_PACK_SIZE; }
    bool isEmpty() const { return packSize == 0; }
    
    // Save/Load
    void clear();
};

#endif