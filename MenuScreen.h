#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <windows.h>
#include <string>
#include <vector>
#include "GameData.h"

enum class MenuType {
    MAIN_MENU,
    SHOP,
    ACHIEVEMENTS,
    LEADERBOARD,
    SETTINGS,
    DAILY_CHALLENGE
};

class MenuScreen {
private:
    GameData* gameData;
    MenuType currentMenu;
    int windowWidth;
    int windowHeight;
    
    // UI elements
    std::vector<RECT> buttons;
    std::vector<std::string> buttonLabels;
    int hoveredButton;
    int scrollOffset;
    
    void drawMainMenu(HDC hdc);
    void drawShop(HDC hdc);
    void drawAchievements(HDC hdc);
    void drawLeaderboard(HDC hdc);
    void drawDailyChallenge(HDC hdc);
    
    void drawButton(HDC hdc, RECT rect, const std::string& text, bool enabled = true, bool hovered = false);
    void drawSkinCard(HDC hdc, int x, int y, int width, int height, const CubeSkin& skin, bool equipped);
    void drawAchievementCard(HDC hdc, int x, int y, int width, int height, const Achievement& achievement);
    void drawLeaderboardEntry(HDC hdc, int x, int y, int width, int height, int rank, const LeaderboardEntry& entry);
    void drawProgressBar(HDC hdc, int x, int y, int width, int height, int progress, int total);
    
    bool isPointInRect(POINT pt, RECT rect);
    
public:
    MenuScreen(GameData* data, int width, int height);
    
    void setSize(int width, int height);
    void setMenu(MenuType menu);
    MenuType getCurrentMenu() const { return currentMenu; }
    
    void draw(HDC hdc);
    bool handleClick(int x, int y);
    void handleMouseMove(int x, int y);
    void handleScroll(int delta);
    
    // Returns true if should close menu and return to game
    bool shouldReturnToGame() const;
};

#endif // MENUSCREEN_H
