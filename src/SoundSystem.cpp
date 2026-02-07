// src/SoundSystem.cpp
#include "SoundSystem.h"
#include <iostream>
#include <random>
#include <ctime>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

SoundSystem::SoundSystem() : enabled(true) {
    // Initialize sound mappings
    soundMap["howl"] = "AWWWOOOOOOOO!";
    soundMap["growl"] = "GRRRRRRR!";
    soundMap["hunt"] = "*panting* *running*";
    soundMap["eat"] = "CHOMP CHOMP CRUNCH";
    soundMap["injury"] = "YELP!";
    soundMap["victory"] = "SUCCESS!";
    soundMap["defeat"] = "...";
    soundMap["rain"] = "pitter patter...";
    soundMap["wind"] = "whooosh...";
    soundMap["discovery"] = "Hmm?";
    soundMap["pack"] = "Awoo! Awoo! Awoo!";
    soundMap["forest"] = "*birds chirping* *leaves rustling*";
    soundMap["night"] = "*crickets* *owls hooting*";
    soundMap["storm"] = "*thunder* *rain pouring*";
}

void SoundSystem::playSound(const std::string& soundName) {
    if (!enabled) return;
    
    auto it = soundMap.find(soundName);
    if (it != soundMap.end()) {
        std::cout << "[SOUND] " << it->second << std::endl;
        
        // Add simple beep for some sounds
        if (soundName == "howl") {
            consoleBeep(440, 100);
            consoleBeep(330, 150);
        } else if (soundName == "injury") {
            consoleBeep(200, 300);
        } else if (soundName == "victory") {
            consoleBeep(523, 100);
            consoleBeep(659, 100);
            consoleBeep(784, 100);
        }
    }
}

void SoundSystem::playHowl() {
    playSound("howl");
    std::cout << getRandomHowl() << std::endl;
}

void SoundSystem::playGrowl() {
    playSound("growl");
}

void SoundSystem::playHunt() {
    playSound("hunt");
}

void SoundSystem::playEat() {
    playSound("eat");
}

void SoundSystem::playInjury() {
    playSound("injury");
}

void SoundSystem::playVictory() {
    playSound("victory");
}

void SoundSystem::playDefeat() {
    playSound("defeat");
}

void SoundSystem::playWeather() {
    static std::vector<std::string> weatherSounds = {"rain", "wind"};
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, weatherSounds.size() - 1);
    
    playSound(weatherSounds[dist(gen)]);
}

void SoundSystem::playDiscovery() {
    playSound("discovery");
}

void SoundSystem::playPackHowl() {
    playSound("pack");
}

void SoundSystem::playForestAmbiance() {
    if (enabled) {
        std::cout << "[AMBIANCE] " << soundMap["forest"] << std::endl;
    }
}

void SoundSystem::playNightAmbiance() {
    if (enabled) {
        std::cout << "[AMBIANCE] " << soundMap["night"] << std::endl;
    }
}

void SoundSystem::playStormAmbiance() {
    if (enabled) {
        std::cout << "[AMBIANCE] " << soundMap["storm"] << std::endl;
    }
}

std::string SoundSystem::getSoundText(const std::string& soundName) const {
    auto it = soundMap.find(soundName);
    return it != soundMap.end() ? it->second : "";
}

void SoundSystem::consoleBeep(int frequency, int duration) const {
#ifdef _WIN32
    Beep(frequency, duration);
#else
    // For Linux/Mac, we can use system beep or just print
    std::cout << "\a"; // System bell
    usleep(duration * 1000);
#endif
}

std::string SoundSystem::getRandomHowl() const {
    static std::vector<std::string> howls = {
        "Awooooooo!",
        "Owooooo!",
        "Hooowwwlll!",
        "Awoo-woo-woo!",
        "Ooooooooo!",
        "Awoo! Awoo!"
    };
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, howls.size() - 1);
    
    return howls[dist(gen)];
}