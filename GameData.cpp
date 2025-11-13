#include "GameData.h"
#include <windows.h>
#include <fstream>
#include <algorithm>
#include <ctime>
#include <sstream>

GameData::GameData() : sessionStartTime(0), sessionMoves(0) {
    initializeDefaultSkins();
    initializeAchievements();
    loadFromFile();
    refreshDailyChallenge();
}

void GameData::initializeDefaultSkins() {
    // Classic skin (default) - Colores estándar del Rubik's Cube oficial
    CubeSkin classic;
    classic.id = "classic";
    classic.name = "Classic";
    classic.description = "The original Rubik's Cube colors";
    classic.price = 0;
    classic.unlocked = true;
    // Colores oficiales del Rubik's Cube:
    classic.colorWhite = RGB(255, 255, 255);   // Blanco puro
    classic.colorYellow = RGB(255, 213, 0);    // Amarillo oficial
    classic.colorRed = RGB(183, 18, 52);       // Rojo oficial
    classic.colorOrange = RGB(255, 88, 0);     // Naranja oficial
    classic.colorGreen = RGB(0, 155, 72);      // Verde oficial
    classic.colorBlue = RGB(0, 70, 173);       // Azul oficial
    classic.edgeColor = RGB(0, 0, 0);          // Negro para bordes
    skins[classic.id] = classic;
    
    // Neon skin
    CubeSkin neon;
    neon.id = "neon";
    neon.name = "Neon Glow";
    neon.description = "Bright neon colors that pop!";
    neon.price = 500;
    neon.unlocked = false;
    neon.colorWhite = RGB(245, 245, 245);
    neon.colorYellow = RGB(255, 255, 0);
    neon.colorRed = RGB(255, 0, 102);
    neon.colorOrange = RGB(255, 102, 0);
    neon.colorGreen = RGB(0, 255, 102);
    neon.colorBlue = RGB(0, 102, 255);
    neon.edgeColor = RGB(0, 0, 0);
    skins[neon.id] = neon;
    
    // Pastel skin
    CubeSkin pastel;
    pastel.id = "pastel";
    pastel.name = "Pastel Dreams";
    pastel.description = "Soft, calming pastel colors";
    pastel.price = 300;
    pastel.unlocked = false;
    pastel.colorWhite = RGB(255, 249, 230);
    pastel.colorYellow = RGB(255, 244, 163);
    pastel.colorRed = RGB(255, 179, 186);
    pastel.colorOrange = RGB(255, 223, 186);
    pastel.colorGreen = RGB(186, 255, 201);
    pastel.colorBlue = RGB(186, 225, 255);
    pastel.edgeColor = RGB(128, 128, 128);
    skins[pastel.id] = pastel;
    
    // Gold skin (premium)
    CubeSkin gold;
    gold.id = "gold";
    gold.name = "Golden Luxury";
    gold.description = "Luxurious gold and metallic finish";
    gold.price = 1000;
    gold.unlocked = false;
    gold.colorWhite = RGB(255, 255, 255);
    gold.colorYellow = RGB(255, 215, 0);
    gold.colorRed = RGB(184, 134, 11);
    gold.colorOrange = RGB(218, 165, 32);
    gold.colorGreen = RGB(192, 192, 192);
    gold.colorBlue = RGB(70, 130, 180);
    gold.edgeColor = RGB(0, 0, 0);
    skins[gold.id] = gold;
    
    // Dark mode skin
    CubeSkin dark;
    dark.id = "dark";
    dark.name = "Dark Matter";
    dark.description = "Sleek dark theme for night solvers";
    dark.price = 400;
    dark.unlocked = false;
    dark.colorWhite = RGB(224, 224, 224);
    dark.colorYellow = RGB(255, 165, 0);
    dark.colorRed = RGB(139, 0, 0);
    dark.colorOrange = RGB(255, 69, 0);
    dark.colorGreen = RGB(0, 100, 0);
    dark.colorBlue = RGB(0, 0, 139);
    dark.edgeColor = RGB(26, 26, 26);
    skins[dark.id] = dark;
    
    // Rainbow skin (premium)
    CubeSkin rainbow;
    rainbow.id = "rainbow";
    rainbow.name = "Rainbow Party";
    rainbow.description = "Vibrant rainbow spectrum";
    rainbow.price = 800;
    rainbow.unlocked = false;
    rainbow.colorWhite = RGB(255, 255, 255);
    rainbow.colorYellow = RGB(255, 255, 0);
    rainbow.colorRed = RGB(255, 0, 0);
    rainbow.colorOrange = RGB(255, 127, 0);
    rainbow.colorGreen = RGB(0, 255, 0);
    rainbow.colorBlue = RGB(0, 0, 255);
    rainbow.edgeColor = RGB(0, 0, 0);
    skins[rainbow.id] = rainbow;
    
    stats.currentSkin = "classic";
}

void GameData::initializeAchievements() {
    Achievement first;
    first.id = "first_solve";
    first.name = "First Victory!";
    first.description = "Solve your first Rubik's Cube";
    first.reward = 100;
    first.target = 1;
    achievements[first.id] = first;
    
    Achievement speed10;
    speed10.id = "speed_10";
    speed10.name = "Speed Cuber";
    speed10.description = "Complete 10 solves";
    speed10.reward = 200;
    speed10.target = 10;
    achievements[speed10.id] = speed10;
    
    Achievement speed100;
    speed100.id = "speed_100";
    speed100.name = "Cube Master";
    speed100.description = "Complete 100 solves";
    speed100.reward = 1000;
    speed100.target = 100;
    achievements[speed100.id] = speed100;
    
    Achievement efficient;
    efficient.id = "efficient";
    efficient.name = "Efficiency Expert";
    efficient.description = "Solve in under 50 moves";
    efficient.reward = 300;
    efficient.target = 1;
    achievements[efficient.id] = efficient;
    
    Achievement dedicated;
    dedicated.id = "dedicated";
    dedicated.name = "Dedicated Solver";
    dedicated.description = "Play for 1 hour total";
    dedicated.reward = 250;
    dedicated.target = 3600;
    achievements[dedicated.id] = dedicated;
    
    Achievement collector;
    collector.id = "collector";
    collector.name = "Skin Collector";
    collector.description = "Unlock 3 different skins";
    collector.reward = 500;
    collector.target = 3;
    achievements[collector.id] = collector;
}

std::string GameData::getDataFilePath() {
    return "rubikscube_data.dat";
}

void GameData::saveToFile() {
    std::ofstream file(getDataFilePath());
    if (!file.is_open()) return;
    
    // Save player stats
    file << "STATS\n";
    file << stats.playerName << "\n";
    file << stats.totalSolves << "\n";
    file << stats.bestMoves << "\n";
    file << stats.bestTime << "\n";
    file << stats.totalMoves << "\n";
    file << stats.totalPlayTime << "\n";
    file << stats.coins << "\n";
    file << stats.premiumCurrency << "\n";
    file << stats.currentSkin << "\n";
    
    // Save unlocked skins
    file << "SKINS\n";
    for (auto& pair : skins) {
        if (pair.second.unlocked) {
            file << pair.first << "\n";
        }
    }
    file << "END\n";
    
    // Save achievements
    file << "ACHIEVEMENTS\n";
    for (auto& pair : achievements) {
        file << pair.first << " " << pair.second.progress << " " << pair.second.unlocked << "\n";
    }
    file << "END\n";
    
    // Save leaderboard
    file << "LEADERBOARD\n";
    for (auto& entry : localLeaderboard) {
        file << entry.playerName << "|" << entry.moves << "|" << entry.time << "|" << entry.timestamp << "\n";
    }
    file << "END\n";
    
    // Save daily challenge
    file << "DAILY\n";
    file << dailyChallenge.seed << " " << dailyChallenge.completed << " " << dailyChallenge.date << "\n";
    file << "END\n";
    
    file.close();
}

void GameData::loadFromFile() {
    std::ifstream file(getDataFilePath());
    if (!file.is_open()) return;
    
    std::string line;
    while (std::getline(file, line)) {
        if (line == "STATS") {
            std::getline(file, stats.playerName);
            file >> stats.totalSolves >> stats.bestMoves >> stats.bestTime;
            file >> stats.totalMoves >> stats.totalPlayTime;
            file >> stats.coins >> stats.premiumCurrency;
            file.ignore();
            std::getline(file, stats.currentSkin);
        }
        else if (line == "SKINS") {
            while (std::getline(file, line) && line != "END") {
                if (skins.find(line) != skins.end()) {
                    skins[line].unlocked = true;
                }
            }
        }
        else if (line == "ACHIEVEMENTS") {
            while (std::getline(file, line) && line != "END") {
                std::istringstream iss(line);
                std::string id;
                int progress, unlocked;
                iss >> id >> progress >> unlocked;
                if (achievements.find(id) != achievements.end()) {
                    achievements[id].progress = progress;
                    achievements[id].unlocked = unlocked != 0;
                }
            }
        }
        else if (line == "LEADERBOARD") {
            while (std::getline(file, line) && line != "END") {
                LeaderboardEntry entry;
                size_t pos1 = line.find('|');
                size_t pos2 = line.find('|', pos1 + 1);
                size_t pos3 = line.find('|', pos2 + 1);
                
                entry.playerName = line.substr(0, pos1);
                entry.moves = std::atoi(line.substr(pos1 + 1, pos2 - pos1 - 1).c_str());
                entry.time = std::atoi(line.substr(pos2 + 1, pos3 - pos2 - 1).c_str());
                entry.timestamp = std::atoll(line.substr(pos3 + 1).c_str());
                
                localLeaderboard.push_back(entry);
            }
        }
        else if (line == "DAILY") {
            int completed;
            file >> dailyChallenge.seed >> completed >> dailyChallenge.date;
            dailyChallenge.completed = completed != 0;
            file.ignore();
        }
    }
    
    file.close();
}

void GameData::addCoins(int amount) {
    stats.coins += amount;
    saveToFile();
}

void GameData::addPremiumCurrency(int amount) {
    stats.premiumCurrency += amount;
    saveToFile();
}

void GameData::recordSolve(int moves, int timeSeconds) {
    stats.totalSolves++;
    stats.totalMoves += moves;
    
    if (moves < stats.bestMoves || stats.bestMoves == 999999) {
        stats.bestMoves = moves;
    }
    
    if (timeSeconds < stats.bestTime || stats.bestTime == 999999) {
        stats.bestTime = timeSeconds;
    }
    
    // Award coins based on performance
    int coinsEarned = 10;
    if (moves < 100) coinsEarned = 20;
    if (moves < 75) coinsEarned = 30;
    if (moves < 50) coinsEarned = 50;
    
    addCoins(coinsEarned);
    
    // Add to leaderboard
    addLeaderboardEntry(stats.playerName.empty() ? "Player" : stats.playerName, moves, timeSeconds);
    
    // Check achievements
    updateAchievement("first_solve", 1);
    updateAchievement("speed_10", stats.totalSolves);
    updateAchievement("speed_100", stats.totalSolves);
    if (moves < 50) {
        updateAchievement("efficient", 1);
    }
    
    saveToFile();
}

std::vector<CubeSkin> GameData::getAllSkins() {
    std::vector<CubeSkin> result;
    for (auto& pair : skins) {
        result.push_back(pair.second);
    }
    return result;
}

CubeSkin* GameData::getSkin(const std::string& id) {
    if (skins.find(id) != skins.end()) {
        return &skins[id];
    }
    return nullptr;
}

bool GameData::purchaseSkin(const std::string& id) {
    CubeSkin* skin = getSkin(id);
    if (!skin || skin->unlocked) return false;
    
    if (stats.coins >= skin->price) {
        stats.coins -= skin->price;
        skin->unlocked = true;
        
        // Check collector achievement
        int unlockedCount = 0;
        for (auto& pair : skins) {
            if (pair.second.unlocked) unlockedCount++;
        }
        updateAchievement("collector", unlockedCount);
        
        saveToFile();
        return true;
    }
    
    return false;
}

void GameData::equipSkin(const std::string& id) {
    CubeSkin* skin = getSkin(id);
    if (skin && skin->unlocked) {
        stats.currentSkin = id;
        saveToFile();
    }
}

CubeSkin* GameData::getCurrentSkin() {
    return getSkin(stats.currentSkin);
}

std::vector<Achievement> GameData::getAllAchievements() {
    std::vector<Achievement> result;
    for (auto& pair : achievements) {
        result.push_back(pair.second);
    }
    return result;
}

void GameData::updateAchievement(const std::string& id, int progress) {
    if (achievements.find(id) == achievements.end()) return;
    
    Achievement& ach = achievements[id];
    if (ach.unlocked) return;
    
    ach.progress = progress;
    
    if (ach.progress >= ach.target) {
        ach.unlocked = true;
        addCoins(ach.reward);
    }
    
    saveToFile();
}

void GameData::checkAchievements() {
    updateAchievement("dedicated", stats.totalPlayTime);
}

std::vector<LeaderboardEntry> GameData::getLeaderboard() {
    // Sort by moves (ascending)
    std::vector<LeaderboardEntry> sorted = localLeaderboard;
    std::sort(sorted.begin(), sorted.end(), 
              [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
                  return a.moves < b.moves;
              });
    
    // Return top 10
    if (sorted.size() > 10) {
        sorted.resize(10);
    }
    
    return sorted;
}

void GameData::addLeaderboardEntry(const std::string& name, int moves, int time) {
    LeaderboardEntry entry;
    entry.playerName = name;
    entry.moves = moves;
    entry.time = time;
    entry.timestamp = std::time(nullptr);
    
    localLeaderboard.push_back(entry);
    
    // Keep only top 100
    if (localLeaderboard.size() > 100) {
        std::sort(localLeaderboard.begin(), localLeaderboard.end(),
                  [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
                      return a.moves < b.moves;
                  });
        localLeaderboard.resize(100);
    }
    
    saveToFile();
}

DailyChallenge& GameData::getDailyChallenge() {
    return dailyChallenge;
}

void GameData::completeDailyChallenge(int moves) {
    if (!dailyChallenge.completed) {
        dailyChallenge.completed = true;
        addCoins(dailyChallenge.rewardCoins);
        
        // Bonus coins for beating target
        if (moves <= dailyChallenge.targetMoves) {
            addCoins(50);
        }
        
        saveToFile();
    }
}

void GameData::refreshDailyChallenge() {
    time_t now = std::time(nullptr);
    time_t daysSinceEpoch = now / 86400;
    time_t lastDaysSinceEpoch = dailyChallenge.date / 86400;
    
    if (daysSinceEpoch != lastDaysSinceEpoch) {
        // New day, new challenge
        dailyChallenge.seed = static_cast<int>(daysSinceEpoch);
        dailyChallenge.targetMoves = 15 + (dailyChallenge.seed % 10);
        dailyChallenge.rewardCoins = 100;
        dailyChallenge.completed = false;
        dailyChallenge.date = now;
        saveToFile();
    }
}

void GameData::startSession() {
    sessionStartTime = std::time(nullptr);
    sessionMoves = 0;
}

void GameData::endSession() {
    if (sessionStartTime > 0) {
        time_t sessionDuration = std::time(nullptr) - sessionStartTime;
        stats.totalPlayTime += static_cast<int>(sessionDuration);
        checkAchievements();
        saveToFile();
    }
}

void GameData::trackMove() {
    sessionMoves++;
}
