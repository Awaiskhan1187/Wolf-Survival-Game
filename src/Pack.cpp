// src/Pack.cpp - FIXED VERSION
#include "Pack.h"
#include <random>
#include <algorithm>

WolfPack::WolfPack() : head(nullptr), packSize(0) {}

WolfPack::~WolfPack() {
    clear();
}

void WolfPack::clear() {
    while (head) {
        PackMember* temp = head;
        head = head->next;
        delete temp;
    }
    packSize = 0;
}

PackMember* WolfPack::findMember(const std::string& name) {
    PackMember* current = head;
    while (current) {
        if (current->name == name) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// PUBLIC getMember() implementation
PackMember* WolfPack::getMember(const std::string& name) {
    return findMember(name);
}

bool WolfPack::addMember(const std::string& name, WolfRole role, int strength, int huntingSkill) {
    if (isFull() || findMember(name)) {
        return false;
    }
    
    PackMember* newMember = new PackMember(name, role, strength, huntingSkill);
    newMember->next = head;
    head = newMember;
    packSize++;
    
    return true;
}

bool WolfPack::removeMember(const std::string& name) {
    if (!head) return false;
    
    if (head->name == name) {
        PackMember* temp = head;
        head = head->next;
        delete temp;
        packSize--;
        return true;
    }
    
    PackMember* current = head;
    while (current->next) {
        if (current->next->name == name) {
            PackMember* temp = current->next;
            current->next = current->next->next;
            delete temp;
            packSize--;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

int WolfPack::getHuntingBonus() const {
    int bonus = 0;
    PackMember* current = head;
    while (current) {
        if (current->role == WolfRole::HUNTER) {
            bonus += current->huntingSkill / 10;
        }
        current = current->next;
    }
    return std::min(40, bonus);
}

int WolfPack::getDefenseBonus() const {
    int bonus = 0;
    PackMember* current = head;
    while (current) {
        if (current->role == WolfRole::GUARD) {
            bonus += current->strength / 10;
        }
        current = current->next;
    }
    return std::min(30, bonus);
}

int WolfPack::getFoodRequirement() const {
    return packSize * 5;
}

void WolfPack::updateAllLoyalty(int change) {
    PackMember* current = head;
    while (current) {
        current->updateLoyalty(change);
        current = current->next;
    }
}

bool WolfPack::checkAlphaChallenge() const {
    if (packSize < 3) return false;
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);
    
    PackMember* current = head;
    while (current) {
        if (current->role != WolfRole::ALPHA && current->strength > 70) {
            if (dis(gen) < 10) {
                return true;
            }
        }
        current = current->next;
    }
    return false;
}

void WolfPack::displayPack() const {
    std::cout << "\n=== WOLF PACK (" << packSize << " members) ===\n";
    
    if (packSize == 0) {
        std::cout << "You are alone.\n";
        return;
    }
    
    PackMember* current = head;
    int index = 1;
    
    while (current) {
        std::cout << index << ". " << current->name;
        
        switch (current->role) {
            case WolfRole::ALPHA: std::cout << " [Alpha]"; break;
            case WolfRole::HUNTER: std::cout << " [Hunter]"; break;
            case WolfRole::SCOUT: std::cout << " [Scout]"; break;
            case WolfRole::GUARD: std::cout << " [Guard]"; break;
            case WolfRole::OMEGA: std::cout << " [Omega]"; break;
        }
        
        std::cout << " | Loyalty: " << current->loyalty 
                  << " | Strength: " << current->strength
                  << " | Hunting: " << current->huntingSkill << "\n";
        
        current = current->next;
        index++;
    }
    
    std::cout << "\nPack Benefits:\n";
    std::cout << "- Hunting Success Bonus: +" << getHuntingBonus() << "%\n";
    std::cout << "- Defense Bonus: +" << getDefenseBonus() << "%\n";
    std::cout << "- Daily Food Requirement: " << getFoodRequirement() << " hunger points\n";
    std::cout << "============================\n";
}

std::vector<PackMember> WolfPack::getAllMembers() const {
    std::vector<PackMember> members;
    PackMember* current = head;
    
    while (current) {
        members.push_back(*current);
        current = current->next;
    }
    
    return members;
}