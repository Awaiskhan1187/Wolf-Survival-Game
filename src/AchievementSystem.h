// src/AchievementSystem.h - FIXED VERSION
#ifndef ACHIEVEMENTSYSTEM_H
#define ACHIEVEMENTSYSTEM_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

enum AchievementID {
    ACH_SURVIVOR_7_DAYS,
    ACH_SURVIVOR_30_DAYS,
    ACH_ALPHA_WOLF,
    ACH_PACK_LEADER,
    ACH_HUNTER_MASTER,
    ACH_EXPLORER,
    ACH_COLLECTOR,
    ACH_LONE_WOLF,
    ACH_FRIENDLY,
    ACH_SURVIVALIST,
    ACH_PERFECT_HEALTH,
    ACH_NO_HUNGER,
    ACH_SPEEDRUNNER,
    ACH_STORY_COMPLETE,
    ACH_ALL_ENDINGS
};

struct Achievement {
    AchievementID id;
    std::string name;
    std::string description;
    std::string icon;
    bool unlocked;
    std::time_t unlockTime;
    int progress;
    int target;
    
    Achievement(AchievementID i, const std::string& n, const std::string& d, 
                const std::string& ic, int t = 100)
        : id(i), name(n), description(d), icon(ic), unlocked(false), 
          unlockTime(0), progress(0), target(t) {}
};

class AchievementSystem {
private:
    std::vector<Achievement> achievements;
    std::map<AchievementID, bool> unlockedMap;
    
    // FIXED: Made these member variables instead of static
    int wolvesRecruited;
    int huntCount;
    int itemsCollected;
    int fullHealthDays;
    int lowHungerDays;
    int endingsFound;
    int locationsVisited;
    int storyNodesVisited;
    
public:
    AchievementSystem();
    
    void initialize();
    void reset(); // ADDED: Reset counters between games
    void unlockAchievement(AchievementID id);
    void updateProgress(AchievementID id, int value);
    bool isUnlocked(AchievementID id) const;
    int getProgress(AchievementID id) const;
    
    // Game event hooks
    void onDaySurvived(int day);
    void onWolfRecruited();
    void onHuntSuccess();
    void onItemCollected();
    void onHealthFull();
    void onHungerLow();
    void onEndingReached(const std::string& endingType, int currentDay);
    void onPackFormed(int size);
    void onExploration();
    void onStoryNode();
    
    std::vector<Achievement> getUnlockedAchievements() const;
    std::vector<Achievement> getLockedAchievements() const;
    std::vector<Achievement> getAllAchievements() const;
    int getTotalUnlocked() const;
    int getTotalAchievements() const;
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
private:
    Achievement* getAchievement(AchievementID id);
    const Achievement* getAchievement(AchievementID id) const;
};

#endif