// src/AchievementSystem.cpp - FIXED VERSION
#include "AchievementSystem.h"
#include <fstream>
#include <iostream>
#include <algorithm>

AchievementSystem::AchievementSystem() 
    : wolvesRecruited(0), huntCount(0), itemsCollected(0),
      fullHealthDays(0), lowHungerDays(0), endingsFound(0),
      locationsVisited(0), storyNodesVisited(0) {
    initialize();
}

void AchievementSystem::initialize() {
    achievements.clear();
    
    achievements.push_back(Achievement(ACH_SURVIVOR_7_DAYS, 
        "Week Survivor", "Survive for 7 days", "📅", 7));
    
    achievements.push_back(Achievement(ACH_SURVIVOR_30_DAYS, 
        "Month Survivor", "Survive for 30 days", "🏆", 30));
    
    achievements.push_back(Achievement(ACH_ALPHA_WOLF, 
        "Alpha Wolf", "Reach the Alpha Wolf ending", "👑"));
    
    achievements.push_back(Achievement(ACH_PACK_LEADER, 
        "Pack Leader", "Form a pack of 5 wolves", "🐺🐺🐺", 5));
    
    achievements.push_back(Achievement(ACH_HUNTER_MASTER, 
        "Hunter Master", "Successfully hunt 10 times", "🎯", 10));
    
    achievements.push_back(Achievement(ACH_EXPLORER, 
        "Explorer", "Visit 15 different locations", "🗺️", 15));
    
    achievements.push_back(Achievement(ACH_COLLECTOR, 
        "Collector", "Collect 20 different items", "📦", 20));
    
    achievements.push_back(Achievement(ACH_LONE_WOLF, 
        "Lone Wolf", "Reach the Lone Wanderer ending", "🚶"));
    
    achievements.push_back(Achievement(ACH_FRIENDLY, 
        "Friendly Wolf", "Maintain reputation above 80 for 5 days", "😊", 5));
    
    achievements.push_back(Achievement(ACH_SURVIVALIST, 
        "Survivalist", "Survive with less than 20 health for 3 days", "💀", 3));
    
    achievements.push_back(Achievement(ACH_PERFECT_HEALTH, 
        "Perfect Health", "Maintain 100 health for 5 consecutive days", "❤️", 5));
    
    achievements.push_back(Achievement(ACH_NO_HUNGER, 
        "Well-Fed", "Keep hunger below 20 for 7 days", "🍖", 7));
    
    achievements.push_back(Achievement(ACH_SPEEDRUNNER, 
        "Speedrunner", "Reach an ending in under 15 days", "⚡", 15));
    
    achievements.push_back(Achievement(ACH_STORY_COMPLETE, 
        "Story Master", "Experience 10 different story nodes", "📖", 10));
    
    achievements.push_back(Achievement(ACH_ALL_ENDINGS, 
        "Completionist", "Unlock all 5 endings", "✅", 5));
    
    for (const auto& ach : achievements) {
        unlockedMap[ach.id] = false;
    }
}

void AchievementSystem::reset() {
    wolvesRecruited = 0;
    huntCount = 0;
    itemsCollected = 0;
    fullHealthDays = 0;
    lowHungerDays = 0;
    endingsFound = 0;
    locationsVisited = 0;
    storyNodesVisited = 0;
    
    for (auto& ach : achievements) {
        if (!ach.unlocked) { // Keep already unlocked achievements
            ach.progress = 0;
        }
    }
}

void AchievementSystem::unlockAchievement(AchievementID id) {
    Achievement* ach = getAchievement(id);
    if (ach && !ach->unlocked) {
        ach->unlocked = true;
        ach->unlockTime = std::time(nullptr);
        ach->progress = ach->target;
        unlockedMap[id] = true;
        
        std::cout << "🏆 ACHIEVEMENT UNLOCKED: " << ach->name << " 🏆\n";
        std::cout << ach->description << "\n";
    }
}

void AchievementSystem::updateProgress(AchievementID id, int value) {
    Achievement* ach = getAchievement(id);
    if (ach && !ach->unlocked) {
        ach->progress = std::min(ach->target, value);
        if (ach->progress >= ach->target) {
            unlockAchievement(id);
        }
    }
}

bool AchievementSystem::isUnlocked(AchievementID id) const {
    auto it = unlockedMap.find(id);
    return it != unlockedMap.end() ? it->second : false;
}

int AchievementSystem::getProgress(AchievementID id) const {
    const Achievement* ach = getAchievement(id);
    return ach ? ach->progress : 0;
}

void AchievementSystem::onDaySurvived(int day) {
    updateProgress(ACH_SURVIVOR_7_DAYS, day);
    updateProgress(ACH_SURVIVOR_30_DAYS, day);
}

void AchievementSystem::onWolfRecruited() {
    wolvesRecruited++;
    updateProgress(ACH_PACK_LEADER, wolvesRecruited);
}

void AchievementSystem::onHuntSuccess() {
    huntCount++;
    updateProgress(ACH_HUNTER_MASTER, huntCount);
}

void AchievementSystem::onItemCollected() {
    itemsCollected++;
    updateProgress(ACH_COLLECTOR, itemsCollected);
}

void AchievementSystem::onHealthFull() {
    fullHealthDays++;
    updateProgress(ACH_PERFECT_HEALTH, fullHealthDays);
}

void AchievementSystem::onHungerLow() {
    lowHungerDays++;
    updateProgress(ACH_NO_HUNGER, lowHungerDays);
}

void AchievementSystem::onEndingReached(const std::string& endingType, int currentDay) {
    endingsFound++;
    updateProgress(ACH_ALL_ENDINGS, endingsFound);
    
    if (endingType == "Alpha Wolf") {
        unlockAchievement(ACH_ALPHA_WOLF);
    } else if (endingType == "Lone Wanderer") {
        unlockAchievement(ACH_LONE_WOLF);
    }
    
    // Check for speedrun
    if (currentDay <= 15) {
        unlockAchievement(ACH_SPEEDRUNNER);
    }
}

void AchievementSystem::onPackFormed(int size) {
    updateProgress(ACH_PACK_LEADER, size);
}

void AchievementSystem::onExploration() {
    locationsVisited++;
    updateProgress(ACH_EXPLORER, locationsVisited);
}

void AchievementSystem::onStoryNode() {
    storyNodesVisited++;
    updateProgress(ACH_STORY_COMPLETE, storyNodesVisited);
}

std::vector<Achievement> AchievementSystem::getUnlockedAchievements() const {
    std::vector<Achievement> unlocked;
    for (const auto& ach : achievements) {
        if (ach.unlocked) {
            unlocked.push_back(ach);
        }
    }
    return unlocked;
}

std::vector<Achievement> AchievementSystem::getLockedAchievements() const {
    std::vector<Achievement> locked;
    for (const auto& ach : achievements) {
        if (!ach.unlocked) {
            locked.push_back(ach);
        }
    }
    return locked;
}

std::vector<Achievement> AchievementSystem::getAllAchievements() const {
    return achievements;
}

int AchievementSystem::getTotalUnlocked() const {
    int count = 0;
    for (const auto& ach : achievements) {
        if (ach.unlocked) count++;
    }
    return count;
}

int AchievementSystem::getTotalAchievements() const {
    return achievements.size();
}

Achievement* AchievementSystem::getAchievement(AchievementID id) {
    for (auto& ach : achievements) {
        if (ach.id == id) return &ach;
    }
    return nullptr;
}

const Achievement* AchievementSystem::getAchievement(AchievementID id) const {
    for (const auto& ach : achievements) {
        if (ach.id == id) return &ach;
    }
    return nullptr;
}

void AchievementSystem::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;
    
    for (const auto& ach : achievements) {
        file << static_cast<int>(ach.id) << " "
             << ach.unlocked << " "
             << ach.unlockTime << " "
             << ach.progress << "\n";
    }
    
    file.close();
}

void AchievementSystem::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    int id;
    bool unlocked;
    std::time_t unlockTime;
    int progress;
    
    while (file >> id >> unlocked >> unlockTime >> progress) {
        Achievement* ach = getAchievement(static_cast<AchievementID>(id));
        if (ach) {
            ach->unlocked = unlocked;
            ach->unlockTime = unlockTime;
            ach->progress = progress;
            unlockedMap[static_cast<AchievementID>(id)] = unlocked;
        }
    }
    
    file.close();
}