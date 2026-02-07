// src/ASCIIArt.cpp - COMPLETE VERSION WITH ALL METHODS
#include "ASCIIArt.h"
#include <random>
#include <ctime>

ASCIIArt::ASCIIArt() : rng(std::random_device{}()) {}

std::string ASCIIArt::getWolfArt(int mood) const {
    switch(mood) {
        case 0: // Normal
            return 
            "  /\\/\\              \n"
            " /    \\             \n"
            "/      \\            \n"
            "|  o  o  |          \n"
            "|    ▼     |        \n"
            "\\            /      \n"
            " \\          /       \n"
            "  \\________/        ";
        case 1: // Alert
            return 
            "  /\\/\\              \n"
            " /    \\             \n"
            "/      \\            \n"
            "|  O  O  |          \n"
            "|    ▼     |        \n"
            "\\   \\____/   /      \n"
            " \\          /       \n"
            "  \\________/        ";
        case 2: // Injured
            return 
            "  /\\/\\              \n"
            " /    \\             \n"
            "/      \\            \n"
            "|  x  x  |          \n"
            "|    ▼     |        \n"
            "\\   /    \\   /      \n"
            " \\ /      \\ /       \n"
            "  \\________/        ";
        case 3: // Happy
            return 
            "  /\\/\\              \n"
            " /    \\             \n"
            "/      \\            \n"
            "|  ^  ^  |          \n"
            "|    ▽     |        \n"
            "\\            /      \n"
            " \\          /       \n"
            "  \\________/        ";
        default:
            return getWolfArt(0);
    }
}

std::string ASCIIArt::getWolfHowling() const {
    return 
    "    /\\/\\                    \n"
    "   /    \\                   \n"
    "  /      \\                  \n"
    " |  o  o  |                 \n"
    " |    ▼     |  AWWWOOOOO!   \n"
    " \\     \\      /             \n"
    "  \\     \\    /              \n"
    "   \\________\\               \n"
    "        |  |                \n"
    "        |  |                \n"
    "    ____|  |____            ";
}

std::string ASCIIArt::getWolfResting() const {
    return 
    "      zzzZZZzzz              \n"
    "      z   /\\   z            \n"
    "     z   /  \\   z           \n"
    "    z   /    \\   z          \n"
    "   z   |  ◡ ◡  |   z        \n"
    "  z   |    ▼    |   z       \n"
    " z   \\__________/   z       \n"
    "z___________________z       ";
}

std::string ASCIIArt::getWolfHunting() const {
    return 
    "          __                 \n"
    "         /  \\_______         \n"
    "        /            \\       \n"
    "       |  >     >     |      \n"
    "       |      ▼       |      \n"
    "        \\            /       \n"
    "         \\          /        \n"
    "          \\________/         \n"
    "               |        |    \n"
    "               |        |    \n"
    "              / \\      / \\   \n"
    "             /   \\____/   \\  ";
}

std::string ASCIIArt::getWolfInjured() const {
    return 
    "     ____                    \n"
    "    /    \\___________       \n"
    "   |  x  x           |       \n"
    "   |     ▼   (wounded) |     \n"
    "    \\                  /     \n"
    "     \\                /      \n"
    "      \\              /       \n"
    "       \\____________/        \n"
    "            \\  /             \n"
    "             \\/              ";
}

std::string ASCIIArt::getWolfAlpha() const {
    return 
    "       ▄▄▄▄▄▄▄▄             \n"
    "      /        \\            \n"
    "     |   ◉  ◉   |           \n"
    "     |     ▽      |         \n"
    "     |   ALPHA   |          \n"
    "      \\          /          \n"
    "       \\        /           \n"
    "        \\______/            \n"
    "           |  |  |          \n"
    "          / \\/ \\/ \\         ";
}

std::string ASCIIArt::getForestScene() const {
    return 
    "      🌲     🌲     🌲       \n"
    "        🌲   🌳   🌲        \n"
    "    🌲    🌲     🌲    🌲   \n"
    "      🌲           🌲       \n"
    "        🐺         🦌       \n"
    "          🍄 🌿 🍄         ";
}

std::string ASCIIArt::getCaveScene() const {
    return 
    "          /\\                \n"
    "         /  \\               \n"
    "        /    \\              \n"
    "       /      \\             \n"
    "      /        \\            \n"
    "     /          \\           \n"
    "    |   🕳️🐺    |          \n"
    "    |____________|          \n"
    "         | |                \n"
    "         |_|                ";
}

// ADDED: Missing method implementations
std::string ASCIIArt::getMountainScene() const {
    return 
    "        /\\                  \n"
    "       /  \\                 \n"
    "      /    \\                \n"
    "     /  🐺  \\               \n"
    "    /________\\              \n"
    "   /          \\             \n"
    "  /    🌲🌲    \\            \n"
    " /______________\\           ";
}

std::string ASCIIArt::getRiverScene() const {
    return 
    "    🌲  🌲  🌲              \n"
    "  ~~~~~~~~~~~~~~~           \n"
    "  ~~~🐺~~~~~~~~~            \n"
    "  ~~~~~~~~~~~~~~~           \n"
    "    🌿  🌿  🌿              \n"
    "      🐟  🐟                ";
}

std::string ASCIIArt::getSnowScene() const {
    return 
    "      ❄️ ❄️ ❄️ ❄️ ❄️        \n"
    "    ❄️   🌲   ❄️   🌲   ❄️  \n"
    "  ❄️ 🌲   🐺   🌲   ❄️ 🌲  \n"
    "    ❄️   🌲   ❄️   🌲   ❄️  \n"
    "      ❄️ ❄️ ❄️ ❄️ ❄️        ";
}

std::string ASCIIArt::getNightScene() const {
    return 
    "      🌙   ✨               \n"
    "    ✨       ✨             \n"
    "      🐺                   \n"
    "  🌲       🌲             \n"
    "    🌲   🌲               \n"
    "      🌲                   ";
}

std::string ASCIIArt::getDeer() const {
    return 
    "          /\\                \n"
    "         /  \\               \n"
    "        /    \\              \n"
    "       |  🦌   |             \n"
    "        \\      /            \n"
    "         \\    /             \n"
    "          \\  /              \n"
    "           \\/               \n"
    "           |  |             \n"
    "          /  \\              ";
}

std::string ASCIIArt::getBear() const {
    return 
    "          🐻                \n"
    "         /||\\              \n"
    "        / || \\             \n"
    "       /  ||  \\            \n"
    "      /   ||   \\           \n"
    "     /____||____\\          \n"
    "          🔥                \n"
    "       DANGER!              ";
}

// ADDED: Missing rabbit method
std::string ASCIIArt::getRabbit() const {
    return 
    "      (\\(\\                 \n"
    "      (-.-)                \n"
    "      o_(\")(\")             \n"
    "       🐰                   \n"
    "     Quick!                ";
}

// ADDED: Missing hunter method
std::string ASCIIArt::getHunter() const {
    return 
    "       🎯                   \n"
    "      /|\\                  \n"
    "     / | \\                 \n"
    "       |                   \n"
    "      / \\                  \n"
    "     /   \\                 \n"
    "   HUNTER!                 \n"
    "   DANGER!                 ";
}

std::string ASCIIArt::getPack() const {
    return 
    "      🐺 🐺 🐺             \n"
    "     🐺  🐺  🐺            \n"
    "      🐺 🐺 🐺             \n"
    "       PACK                \n"
    "  Strength: ████████       ";
}

std::string ASCIIArt::getSnowfall() const {
    return 
    "  ❄️  ❄️   ❄️  ❄️          \n"
    "    ❄️   ❄️   ❄️          \n"
    "  ❄️   ❄️   ❄️   ❄️        \n"
    "    ❄️   ❄️   ❄️          \n"
    "  ❄️  ❄️   ❄️  ❄️          ";
}

std::string ASCIIArt::getRain() const {
    return 
    "  🌧️  🌧️   🌧️  🌧️        \n"
    "    🌧️   🌧️   🌧️        \n"
    "  🌧️   🌧️   🌧️   🌧️      \n"
    "    🌧️   🌧️   🌧️        \n"
    "  🌧️  🌧️   🌧️  🌧️        ";
}

// ADDED: Missing weather methods
std::string ASCIIArt::getFog() const {
    return 
    "  ≈≈≈≈≈≈≈≈≈≈              \n"
    "   ≈≈≈  🐺  ≈≈≈           \n"
    "  ≈≈≈≈≈≈≈≈≈≈              \n"
    "   ≈≈≈≈≈≈≈≈≈              \n"
    "  Limited Visibility       ";
}

std::string ASCIIArt::getSunny() const {
    return 
    "      \\  |  /              \n"
    "       \\ | /               \n"
    "     -- ☀️ --              \n"
    "       / | \\               \n"
    "      /  |  \\              \n"
    "    Beautiful Day!         ";
}

std::string ASCIIArt::getHealthIndicator(int health) const {
    std::string bar;
    int bars = health / 10;
    for (int i = 0; i < 10; i++) {
        if (i < bars) {
            if (health > 70) bar += "█";
            else if (health > 30) bar += "▓";
            else bar += "▒";
        } else {
            bar += "░";
        }
    }
    return "Health: [" + bar + "] " + std::to_string(health) + "%";
}

std::string ASCIIArt::getHungerIndicator(int hunger) const {
    std::string bar;
    int bars = hunger / 10;
    for (int i = 0; i < 10; i++) {
        if (i < bars) {
            if (hunger > 70) bar += "█";
            else if (hunger > 30) bar += "▓";
            else bar += "▒";
        } else {
            bar += "░";
        }
    }
    return "Hunger: [" + bar + "] " + std::to_string(hunger) + "%";
}

std::string ASCIIArt::getEnergyIndicator(int energy) const {
    std::string bar;
    int bars = energy / 10;
    for (int i = 0; i < 10; i++) {
        if (i < bars) {
            if (energy > 70) bar += "█";
            else if (energy > 30) bar += "▓";
            else bar += "▒";
        } else {
            bar += "░";
        }
    }
    return "Energy: [" + bar + "] " + std::to_string(energy) + "%";
}

std::string ASCIIArt::getRandomScene() const {
    std::vector<std::string> scenes = {
        getForestScene(),
        getSnowScene(),
        getNightScene(),
        getCaveScene()
    };
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, scenes.size() - 1);
    return scenes[dist(gen)];
}

std::vector<std::string> ASCIIArt::getHuntAnimation() const {
    return {
        "🐺 -> 🦌",
        "🐺 --> 🦌",
        "🐺 ---> 🦌",
        "🐺 ----> 🦌*",
        "🐺 -----> *🦌*",
        "🐺 ------> SUCCESS!"
    };
}

// ADDED: Missing animation methods
std::vector<std::string> ASCIIArt::getTravelAnimation() const {
    return {
        "🐺     |     ",
        " 🐺    |     ",
        "  🐺   |     ",
        "   🐺  |     ",
        "    🐺 |     ",
        "     🐺|     "
    };
}

std::vector<std::string> ASCIIArt::getRestAnimation() const {
    return {
        "🐺 (awake)   ",
        "🐺 (drowsy)  ",
        "😴 (sleeping)",
        "😴 Zzz...    ",
        "😴 ZZZ...    ",
        "🐺 (rested!)  "
    };
}

std::string ASCIIArt::getAlphaEndingArt() const {
    return 
    "╔═══════════════════════════╗\n"
    "║      ALPHA WOLF ENDING     ║\n"
    "╚═══════════════════════════╝\n"
    "                              \n"
    "       ▄▄▄▄▄▄▄▄              \n"
    "      /        \\             \n"
    "     |   ◉  ◉   |            \n"
    "     |     ▽      |          \n"
    "     |              |        \n"
    "     |    LEADER    |        \n"
    "     |     OF THE   |        \n"
    "     |     PACK     |        \n"
    "      \\____________/         \n"
    "           |  |  |           \n"
    "          🐺 🐺 🐺          \n"
    "         🐺  🐺  🐺         \n"
    "    You rule the wilderness! ";
}

// ADDED: Missing ending art methods
std::string ASCIIArt::getLoneEndingArt() const {
    return 
    "╔═══════════════════════════╗\n"
    "║   LONE WANDERER ENDING    ║\n"
    "╚═══════════════════════════╝\n"
    "                              \n"
    "         🌙                   \n"
    "       ✨   ✨               \n"
    "          🐺                  \n"
    "        /    \\               \n"
    "       /      \\              \n"
    "      /________\\             \n"
    "                              \n"
    "   You walk alone...          \n"
    "   But you are free.          ";
}

std::string ASCIIArt::getDeathEndingArt() const {
    return 
    "╔═══════════════════════════╗\n"
    "║      TRAGIC DEATH ENDING   ║\n"
    "╚═══════════════════════════╝\n"
    "                              \n"
    "       ☠️ ☠️ ☠️             \n"
    "      /        \\             \n"
    "     |   X  X   |            \n"
    "     |     ▽      |          \n"
    "     |              |        \n"
    "     |   GAME OVER  |        \n"
    "     |              |        \n"
    "     |              |        \n"
    "      \\____________/         \n"
    "                              \n"
    "   The wilderness was too harsh...";
}

std::string ASCIIArt::getReunionEndingArt() const {
    return 
    "╔═══════════════════════════╗\n"
    "║      REUNION ENDING       ║\n"
    "╚═══════════════════════════╝\n"
    "                              \n"
    "      🐺 ❤️ 🐺              \n"
    "     🐺  🐺  🐺             \n"
    "    🐺   🐺   🐺            \n"
    "                              \n"
    "  You found your pack!        \n"
    "  Together again at last.     \n"
    "                              \n"
    "    Family Reunited!          ";
}

std::string ASCIIArt::getSacrificeEndingArt() const {
    return 
    "╔═══════════════════════════╗\n"
    "║     SACRIFICE ENDING      ║\n"
    "╚═══════════════════════════╝\n"
    "                              \n"
    "         🌟                   \n"
    "        ✨✨                  \n"
    "      ✨  🐺  ✨             \n"
    "        ✨✨                  \n"
    "         🌟                   \n"
    "                              \n"
    "  Your sacrifice saved        \n"
    "  the pack. You are a         \n"
    "  legend now.                 ";
}