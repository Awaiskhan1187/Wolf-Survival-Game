// src/SoundSystem.h
#ifndef SOUNDSYSTEM_H
#define SOUNDSYSTEM_H

#include <string>
#include <map>
#include <vector>

class SoundSystem {
private:
    bool enabled;
    std::map<std::string, std::string> soundMap;
    
    void consoleBeep(int frequency, int duration) const;
    std::string getRandomHowl() const;
    
public:
    SoundSystem();
    
    void setEnabled(bool enable) { enabled = enable; }
    bool isEnabled() const { return enabled; }
    
    // General sound playing
    void playSound(const std::string& soundName);
    
    // Specific sounds
    void playHowl();
    void playGrowl();
    void playHunt();
    void playEat();
    void playInjury();
    void playVictory();
    void playDefeat();
    void playWeather();
    void playDiscovery();
    void playPackHowl();
    
    // Ambiance
    void playForestAmbiance();
    void playNightAmbiance();
    void playStormAmbiance();
    
    // Get sound text without playing
    std::string getSoundText(const std::string& soundName) const;
};

#endif
