// src/Inventory.h - FIXED VERSION
#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <vector>
#include <iostream>

enum class ItemType {
    FOOD,
    HERB,
    TOOL,
    MAP,
    SPECIAL
};

struct InventoryItem {
    std::string name;
    std::string description;
    ItemType type;
    int effectValue;
    int quantity;
    
    InventoryItem* next;
    
    InventoryItem(const std::string& n, const std::string& desc, ItemType t, int ev, int q)
        : name(n), description(desc), type(t), effectValue(ev), quantity(q), next(nullptr) {}
    
    InventoryItem(const std::string& n, ItemType t, int ev, int q)
        : name(n), description(""), type(t), effectValue(ev), quantity(q), next(nullptr) {}
    
    InventoryItem() : name(""), description(""), type(ItemType::FOOD), effectValue(0), quantity(0), next(nullptr) {}
    
    // Copy constructor for InventoryItem
    InventoryItem(const InventoryItem& other)
        : name(other.name), description(other.description), type(other.type), 
          effectValue(other.effectValue), quantity(other.quantity), next(nullptr) {}
    
    // Assignment operator
    InventoryItem& operator=(const InventoryItem& other) {
        if (this != &other) {
            name = other.name;
            description = other.description;
            type = other.type;
            effectValue = other.effectValue;
            quantity = other.quantity;
            next = nullptr;
        }
        return *this;
    }
};

class Inventory {
private:
    InventoryItem* head;
    int itemCount;
    const int MAX_ITEMS = 10;
    
    InventoryItem* findItem(const std::string& name);
    
public:
    Inventory();
    ~Inventory();
    
    Inventory(const Inventory& other);
    Inventory& operator=(const Inventory& other);
    
    bool addItem(const InventoryItem& item);
    bool useItem(const std::string& name, int& effect);
    bool removeItem(const std::string& name);
    bool hasItem(const std::string& name) const;
    int getItemCount() const { return itemCount; }
    bool isFull() const { return itemCount >= MAX_ITEMS; }
    
    void display() const;
    void clear();
    
    std::vector<InventoryItem> getAllItems() const;
};

#endif