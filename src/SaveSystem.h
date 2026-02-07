// src/SaveSystem.h
#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "Types.h"
#include "Inventory.h"
#include "Pack.h"
#include <string>
#include <vector>
#include <fstream>
#include <ctime>

struct SaveSlot {
    int slotNumber;
    std::string saveName;
    std::time_t saveTime;
    int day;
    bool isEmpty;
    
    SaveSlot(int num) : slotNumber(num), saveTime(0), day(0), isEmpty(true) {}
};

struct GameSaveData {
    std::string saveName;
    std::time_t saveTime;
    int currentDay;
    int currentNodeId;
    WolfStats wolfStats;
    std::vector<InventoryItem> inventoryItems;
    std::vector<PackMember> packMembers;
    std::vector<std::string> eventLog;
    
    GameSaveData() : saveTime(0), currentDay(1), currentNodeId(0) {}
};

class SaveSystem {
private:
    std::string saveDirectory;
    const int MAX_SAVE_SLOTS = 5;
    
    std::string getSlotFilename(int slot) const;
    std::string getAutoSaveFilename() const;
    bool isValidSlot(int slot) const { return slot >= 1 && slot <= MAX_SAVE_SLOTS; }
    bool doesSlotExist(int slot) const;
    
    void writeSaveFile(const std::string& filename, const GameSaveData& data);
    bool readSaveFile(const std::string& filename, GameSaveData& data);
    bool createSaveDirectory() const;
    
public:
    SaveSystem(const std::string& directory = "saves/");
    
    std::vector<SaveSlot> getSaveSlots() const;
    bool saveToSlot(int slot, const GameSaveData& data);
    bool loadFromSlot(int slot, GameSaveData& data);
    bool deleteSlot(int slot);
    
    bool autoSave(const GameSaveData& data);
    bool loadAutoSave(GameSaveData& data);
    
    int getMaxSlots() const { return MAX_SAVE_SLOTS; }
};

#endif
