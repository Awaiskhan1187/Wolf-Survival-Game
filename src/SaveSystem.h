// src/SaveSystem.h
#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "Types.h"
#include "Inventory.h"
#include "Pack.h"
#include "ActionQueue.h"
#include <string>
#include <vector>
#include <fstream>
#include <ctime>

struct SaveSlot {
    int slotNumber;
    std::string saveName;
    std::time_t saveTime;
    int day;
    std::string location;
    bool isEmpty;
    
    SaveSlot(int num = 0) 
        : slotNumber(num), saveTime(0), day(1), location("Start"), isEmpty(true) {}
};

struct GameSaveData {
    // Wolf stats
    WolfStats wolfStats;
    
    // Game state
    int currentDay;
    int currentNodeId;
    
    // Inventory
    std::vector<InventoryItem> inventoryItems;
    
    // Pack
    std::vector<PackMember> packMembers;
    
    // Action queue
    std::vector<std::string> queuedActions;
    
    // Event log
    std::vector<std::string> eventLog;
    
    // Meta data
    std::string saveName;
    std::time_t saveTime;
    
    GameSaveData() : currentDay(1), currentNodeId(1), saveTime(0) {}
};

class SaveSystem {
private:
    static const int MAX_SAVE_SLOTS = 3;
    std::string saveDirectory;
    
public:
    SaveSystem(const std::string& directory = "saves/");
    
    // Slot management
    std::vector<SaveSlot> getSaveSlots() const;
    bool saveToSlot(int slot, const GameSaveData& data);
    bool loadFromSlot(int slot, GameSaveData& data);
    bool deleteSlot(int slot);
    
    // Auto-save
    bool autoSave(const GameSaveData& data);
    bool loadAutoSave(GameSaveData& data);
    
    // File operations
    std::string getSlotFilename(int slot) const;
    std::string getAutoSaveFilename() const;
    
    // Validation
    bool isValidSlot(int slot) const { return slot >= 1 && slot <= MAX_SAVE_SLOTS; }
    bool doesSlotExist(int slot) const;
    
private:
    bool createSaveDirectory() const;
    void writeSaveFile(const std::string& filename, const GameSaveData& data);
    bool readSaveFile(const std::string& filename, GameSaveData& data);
};

#endif