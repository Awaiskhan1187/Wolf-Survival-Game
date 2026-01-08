// src/Inventory.cpp - UPDATED VERSION
#include "Inventory.h"
#include <vector>

// src/Inventory.cpp - FIXED VERSION
#include "Inventory.h"
#include <vector>








// ... rest of the Inventory.cpp remains the same ...

















Inventory::Inventory() : head(nullptr), itemCount(0) {}

Inventory::~Inventory() {
    clear();
}

Inventory::Inventory(const Inventory& other) : head(nullptr), itemCount(0) {
    // Deep copy
    InventoryItem* current = other.head;
    while (current) {
        addItem(InventoryItem(*current)); // Use copy constructor
        current = current->next;
    }
}

Inventory& Inventory::operator=(const Inventory& other) {
    if (this != &other) {
        clear();
        InventoryItem* current = other.head;
        while (current) {
            addItem(InventoryItem(*current)); // Use copy constructor
            current = current->next;
        }
    }
    return *this;
}

void Inventory::clear() {
    while (head) {
        InventoryItem* temp = head;
        head = head->next;
        delete temp;
    }
    itemCount = 0;
}

InventoryItem* Inventory::findItem(const std::string& name) {
    InventoryItem* current = head;
    while (current) {
        if (current->name == name) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool Inventory::addItem(const InventoryItem& item) {
    if (isFull()) {
        std::cout << "Inventory full! Cannot add " << item.name << "\n";
        return false;
    }
    
    // Check if item already exists
    InventoryItem* existing = findItem(item.name);
    if (existing) {
        existing->quantity += item.quantity;
        itemCount++;
        return true;
    }
    
    // Create new item at beginning of list
    InventoryItem* newItem = new InventoryItem(item.name, item.description, item.type, item.effectValue, item.quantity);
    newItem->next = head;
    head = newItem;
    itemCount++;
    
    return true;
}

bool Inventory::useItem(const std::string& name, int& effect) {
    InventoryItem* item = findItem(name);
    if (!item || item->quantity <= 0) {
        return false;
    }
    
    effect = item->effectValue;
    item->quantity--;
    
    if (item->quantity <= 0) {
        removeItem(name);
    }
    
    return true;
}

bool Inventory::removeItem(const std::string& name) {
    if (!head) return false;
    
    // If head is the item to remove
    if (head->name == name) {
        InventoryItem* temp = head;
        head = head->next;
        delete temp;
        itemCount--;
        return true;
    }
    
    // Search for item
    InventoryItem* current = head;
    while (current->next) {
        if (current->next->name == name) {
            InventoryItem* temp = current->next;
            current->next = current->next->next;
            delete temp;
            itemCount--;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

bool Inventory::hasItem(const std::string& name) const {
    InventoryItem* current = head;
    while (current) {
        if (current->name == name) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void Inventory::display() const {
    std::cout << "\n=== INVENTORY (" << itemCount << "/" << MAX_ITEMS << " slots) ===\n";
    
    if (itemCount == 0) {
        std::cout << "Empty\n";
        return;
    }
    
    InventoryItem* current = head;
    int index = 1;
    
    while (current) {
        std::cout << index << ". " << current->name 
                  << " x" << current->quantity;
        
        if (!current->description.empty()) {
            std::cout << " - " << current->description;
        }
        
        switch (current->type) {
            case ItemType::FOOD:
                std::cout << " [Food: -" << current->effectValue << " hunger]";
                break;
            case ItemType::HERB:
                std::cout << " [Herb: +" << current->effectValue << " health]";
                break;
            case ItemType::TOOL:
                std::cout << " [Tool]";
                break;
            case ItemType::MAP:
                std::cout << " [Map: Reveals paths]";
                break;
            case ItemType::SPECIAL:
                std::cout << " [Special]";
                break;
        }
        
        std::cout << "\n";
        current = current->next;
        index++;
    }
    
    std::cout << "=======================\n";
}

std::vector<InventoryItem> Inventory::getAllItems() const {
    std::vector<InventoryItem> items;
    InventoryItem* current = head;
    
    while (current) {
        items.push_back(*current);
        current = current->next;
    }
    
    return items;
}