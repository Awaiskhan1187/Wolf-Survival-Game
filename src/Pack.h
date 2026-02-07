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
    int loyalty;
    int strength;
    int huntingSkill;
    
    PackMember* next;
    
    PackMember(const std::string& n, WolfRole r, int str, int hunt)
        : name(n), role(r), loyalty(50), strength(str), huntingSkill(hunt), next(nullptr) {}
    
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
    const int MAX_PACK_SIZE = 10;
    
    PackMember* findMember(const std::string& name);
    
public:
    WolfPack();
    ~WolfPack();
    
    bool addMember(const std::string& name, WolfRole role, int strength, int huntingSkill);
    bool removeMember(const std::string& name);
    PackMember* getMember(const std::string& name);
    
    int getPackSize() const { return packSize; }
    bool isFull() const { return packSize >= MAX_PACK_SIZE; }
    bool isEmpty() const { return packSize == 0; }
    
    int getHuntingBonus() const;
    int getDefenseBonus() const;
    int getFoodRequirement() const;
    
    void updateAllLoyalty(int change);
    bool checkAlphaChallenge() const;
    
    void displayPack() const;
    void clear();
    
    std::vector<PackMember> getAllMembers() const;
};

#endif
