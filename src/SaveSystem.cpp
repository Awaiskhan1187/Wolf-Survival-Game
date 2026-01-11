// src/SaveSystem.cpp
#include "SaveSystem.h"
#include <iostream>
#include <filesystem>
#include <sstream>
#include <iomanip>

namespace fs = std::filesystem;

SaveSystem::SaveSystem(const std::string& directory) : saveDirectory(directory) {
    createSaveDirectory();
}

bool SaveSystem::createSaveDirectory() const {
    try {
        if (!fs::exists(saveDirectory)) {
            return fs::create_directories(saveDirectory);
        }
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<SaveSlot> SaveSystem::getSaveSlots() const {
    std::vector<SaveSlot> slots;
    
    for (int i = 1; i <= MAX_SAVE_SLOTS; i++) {
        SaveSlot slot(i);
        std::string filename = getSlotFilename(i);
        
        if (fs::exists(filename)) {
            std::ifstream file(filename, std::ios::binary);
            if (file.is_open()) {
                // Read basic info from save file
                std::string saveName;
                std::time_t saveTime;
                int day;
                
                file.read(reinterpret_cast<char*>(&saveTime), sizeof(saveTime));
                file.read(reinterpret_cast<char*>(&day), sizeof(day));
                
                // Read save name length and string
                size_t nameLength;
                file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
                saveName.resize(nameLength);
                file.read(&saveName[0], nameLength);
                
                slot.saveName = saveName;
                slot.saveTime = saveTime;
                slot.day = day;
                slot.isEmpty = false;
                
                file.close();
            }
        }
        slots.push_back(slot);
    }
    
    return slots;
}

bool SaveSystem::saveToSlot(int slot, const GameSaveData& data) {
    if (!isValidSlot(slot)) return false;
    
    std::string filename = getSlotFilename(slot);
    writeSaveFile(filename, data);
    
    return true;
}

bool SaveSystem::loadFromSlot(int slot, GameSaveData& data) {
    if (!isValidSlot(slot) || !doesSlotExist(slot)) return false;
    
    std::string filename = getSlotFilename(slot);
    return readSaveFile(filename, data);
}

bool SaveSystem::deleteSlot(int slot) {
    if (!isValidSlot(slot)) return false;
    
    std::string filename = getSlotFilename(slot);
    try {
        return fs::remove(filename);
    } catch (...) {
        return false;
    }
}

bool SaveSystem::autoSave(const GameSaveData& data) {
    std::string filename = getAutoSaveFilename();
    writeSaveFile(filename, data);
    return true;
}

bool SaveSystem::loadAutoSave(GameSaveData& data) {
    std::string filename = getAutoSaveFilename();
    if (!fs::exists(filename)) return false;
    
    return readSaveFile(filename, data);
}

std::string SaveSystem::getSlotFilename(int slot) const {
    return saveDirectory + "save_slot_" + std::to_string(slot) + ".wgs";
}

std::string SaveSystem::getAutoSaveFilename() const {
    return saveDirectory + "autosave.wgs";
}

bool SaveSystem::doesSlotExist(int slot) const {
    std::string filename = getSlotFilename(slot);
    return fs::exists(filename);
}

void SaveSystem::writeSaveFile(const std::string& filename, const GameSaveData& data) {
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open save file: " << filename << std::endl;
        return;
    }
    
    // Write meta data
    std::time_t currentTime = std::time(nullptr);
    file.write(reinterpret_cast<const char*>(&currentTime), sizeof(currentTime));
    file.write(reinterpret_cast<const char*>(&data.currentDay), sizeof(data.currentDay));
    file.write(reinterpret_cast<const char*>(&data.currentNodeId), sizeof(data.currentNodeId));
    
    // Write save name
    size_t nameLength = data.saveName.size();
    file.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
    file.write(data.saveName.c_str(), nameLength);
    
    // Write wolf stats
    file.write(reinterpret_cast<const char*>(&data.wolfStats), sizeof(data.wolfStats));
    
    // Write inventory
    size_t inventorySize = data.inventoryItems.size();
    file.write(reinterpret_cast<const char*>(&inventorySize), sizeof(inventorySize));
    for (const auto& item : data.inventoryItems) {
        // Write item data
        size_t nameLen = item.name.size();
        size_t descLen = item.description.size();
        
        file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        file.write(item.name.c_str(), nameLen);
        
        file.write(reinterpret_cast<const char*>(&descLen), sizeof(descLen));
        file.write(item.description.c_str(), descLen);
        
        file.write(reinterpret_cast<const char*>(&item.type), sizeof(item.type));
        file.write(reinterpret_cast<const char*>(&item.effectValue), sizeof(item.effectValue));
        file.write(reinterpret_cast<const char*>(&item.quantity), sizeof(item.quantity));
    }
    
    // Write pack members (simplified for now)
    size_t packSize = data.packMembers.size();
    file.write(reinterpret_cast<const char*>(&packSize), sizeof(packSize));
    
    // Write event log
    size_t eventLogSize = data.eventLog.size();
    file.write(reinterpret_cast<const char*>(&eventLogSize), sizeof(eventLogSize));
    for (const auto& event : data.eventLog) {
        size_t eventLen = event.size();
        file.write(reinterpret_cast<const char*>(&eventLen), sizeof(eventLen));
        file.write(event.c_str(), eventLen);
    }
    
    file.close();
}

bool SaveSystem::readSaveFile(const std::string& filename, GameSaveData& data) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open save file: " << filename << std::endl;
        return false;
    }
    
    // Read meta data
    file.read(reinterpret_cast<char*>(&data.saveTime), sizeof(data.saveTime));
    file.read(reinterpret_cast<char*>(&data.currentDay), sizeof(data.currentDay));
    file.read(reinterpret_cast<char*>(&data.currentNodeId), sizeof(data.currentNodeId));
    
    // Read save name
    size_t nameLength;
    file.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
    data.saveName.resize(nameLength);
    file.read(&data.saveName[0], nameLength);
    
    // Read wolf stats
    file.read(reinterpret_cast<char*>(&data.wolfStats), sizeof(data.wolfStats));
    
    // Read inventory
    size_t inventorySize;
    file.read(reinterpret_cast<char*>(&inventorySize), sizeof(inventorySize));
    data.inventoryItems.clear();
    data.inventoryItems.reserve(inventorySize);
    
    for (size_t i = 0; i < inventorySize; i++) {
        InventoryItem item;
        
        size_t nameLen, descLen;
        file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        item.name.resize(nameLen);
        file.read(&item.name[0], nameLen);
        
        file.read(reinterpret_cast<char*>(&descLen), sizeof(descLen));
        item.description.resize(descLen);
        file.read(&item.description[0], descLen);
        
        file.read(reinterpret_cast<char*>(&item.type), sizeof(item.type));
        file.read(reinterpret_cast<char*>(&item.effectValue), sizeof(item.effectValue));
        file.read(reinterpret_cast<char*>(&item.quantity), sizeof(item.quantity));
        
        data.inventoryItems.push_back(item);
    }
    
    // Read pack members
    size_t packSize;
    file.read(reinterpret_cast<char*>(&packSize), sizeof(packSize));
    data.packMembers.clear();
    data.packMembers.reserve(packSize);
    
    // Skip pack data for now (simplified)
    file.seekg(packSize * 100, std::ios::cur); // Approximate size
    
    // Read event log
    size_t eventLogSize;
    file.read(reinterpret_cast<char*>(&eventLogSize), sizeof(eventLogSize));
    data.eventLog.clear();
    data.eventLog.reserve(eventLogSize);
    
    for (size_t i = 0; i < eventLogSize; i++) {
        size_t eventLen;
        file.read(reinterpret_cast<char*>(&eventLen), sizeof(eventLen));
        std::string event;
        event.resize(eventLen);
        file.read(&event[0], eventLen);
        data.eventLog.push_back(event);
    }
    
    file.close();
    return true;
}