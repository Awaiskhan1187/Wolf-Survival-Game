// src/ASCIIArt.h
#ifndef ASCIIART_H
#define ASCIIART_H

#include <string>
#include <vector>
#include <map>
#include <random>

class ASCIIArt {
private:
    std::mt19937 rng;
    
public:
    ASCIIArt();
    
    // Wolf ASCII art
    std::string getWolfArt(int mood = 0) const;
    std::string getWolfHowling() const;
    std::string getWolfResting() const;
    std::string getWolfHunting() const;
    std::string getWolfInjured() const;
    std::string getWolfAlpha() const;
    
    // Scenery ASCII art
    std::string getForestScene() const;
    std::string getCaveScene() const;
    std::string getMountainScene() const;
    std::string getRiverScene() const;
    std::string getSnowScene() const;
    std::string getNightScene() const;
    
    // Creatures
    std::string getDeer() const;
    std::string getBear() const;
    std::string getRabbit() const;
    std::string getHunter() const;
    std::string getPack() const;
    
    // Weather effects
    std::string getSnowfall() const;
    std::string getRain() const;
    std::string getFog() const;
    std::string getSunny() const;
    
    // Status indicators
    std::string getHealthIndicator(int health) const;
    std::string getHungerIndicator(int hunger) const;
    std::string getEnergyIndicator(int energy) const;
    
    // Random scene generator
    std::string getRandomScene() const;
    
    // Animated frame (for action sequences)
    std::vector<std::string> getHuntAnimation() const;
    std::vector<std::string> getTravelAnimation() const;
    std::vector<std::string> getRestAnimation() const;
    
    // Ending art
    std::string getAlphaEndingArt() const;
    std::string getLoneEndingArt() const;
    std::string getDeathEndingArt() const;
    std::string getReunionEndingArt() const;
    std::string getSacrificeEndingArt() const;
};

#endif