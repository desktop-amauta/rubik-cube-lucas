#ifndef GAMEDATA_H
#define GAMEDATA_H

#include <string>
#include <vector>
#include <map>
#include <ctime>

// Skin/Theme data
struct CubeSkin {
    std::string id;
    std::string name;
    std::string description;
    int price;  // 0 = free, >0 = premium currency cost
    bool unlocked;
    
    // Color scheme
    unsigned int colorWhite;
    unsigned int colorYellow;
    unsigned int colorRed;
    unsigned int colorOrange;
    unsigned int colorGreen;
    unsigned int colorBlue;
    unsigned int edgeColor;
    
    CubeSkin() : price(0), unlocked(false), 
                 colorWhite(0xFFFFFF), colorYellow(0xFFDC00), 
                 colorRed(0xDC1414), colorOrange(0xFF8C00),
                 colorGreen(0x00B400), colorBlue(0x0050C8),
                 edgeColor(0x141414) {}
};

// Achievement data
struct Achievement {
    std::string id;
    std::string name;
    std::string description;
    int reward;  // Coins earned
    bool unlocked;
    int progress;
    int target;
    
    Achievement() : reward(0), unlocked(false), progress(0), target(1) {}
};

// Leaderboard entry
struct LeaderboardEntry {
    std::string playerName;
    int moves;
    time_t timestamp;
    int time;  // Seconds
    
    LeaderboardEntry() : moves(0), timestamp(0), time(0) {}
};

// Player stats
struct PlayerStats {
    std::string playerName;
    int totalSolves;
    int bestMoves;
    int bestTime;
    int totalMoves;
    int totalPlayTime;
    int coins;
    int premiumCurrency;
    std::string currentSkin;
    
    PlayerStats() : totalSolves(0), bestMoves(999999), bestTime(999999),
                    totalMoves(0), totalPlayTime(0), coins(0), 
                    premiumCurrency(0), currentSkin("classic") {}
};

// Daily challenge
struct DailyChallenge {
    int seed;
    int targetMoves;
    int rewardCoins;
    bool completed;
    time_t date;
    
    DailyChallenge() : seed(0), targetMoves(20), rewardCoins(100), 
                       completed(false), date(0) {}
};

class GameData {
private:
    PlayerStats stats;
    std::map<std::string, CubeSkin> skins;
    std::map<std::string, Achievement> achievements;
    std::vector<LeaderboardEntry> localLeaderboard;
    DailyChallenge dailyChallenge;
    
    time_t sessionStartTime;
    int sessionMoves;
    
    void initializeDefaultSkins();
    void initializeAchievements();
    std::string getDataFilePath();
    
public:
    GameData();
    
    // Save/Load
    void saveToFile();
    void loadFromFile();
    
    // Player stats
    PlayerStats& getStats() { return stats; }
    void addCoins(int amount);
    void addPremiumCurrency(int amount);
    void recordSolve(int moves, int timeSeconds);
    
    // Skins
    std::vector<CubeSkin> getAllSkins();
    CubeSkin* getSkin(const std::string& id);
    bool purchaseSkin(const std::string& id);
    void equipSkin(const std::string& id);
    CubeSkin* getCurrentSkin();
    
    // Achievements
    std::vector<Achievement> getAllAchievements();
    void updateAchievement(const std::string& id, int progress);
    void checkAchievements();
    
    // Leaderboard
    std::vector<LeaderboardEntry> getLeaderboard();
    void addLeaderboardEntry(const std::string& name, int moves, int time);
    
    // Daily Challenge
    DailyChallenge& getDailyChallenge();
    void completeDailyChallenge(int moves);
    void refreshDailyChallenge();
    
    // Session tracking
    void startSession();
    void endSession();
    void trackMove();
};

#endif // GAMEDATA_H
