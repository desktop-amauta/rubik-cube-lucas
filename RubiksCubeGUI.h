#ifndef RUBIKSCUBEGUI_H
#define RUBIKSCUBEGUI_H

#include "RubiksCube.h"
#include "GameData.h"
#include <windows.h>
#include <string>
#include <vector>

// Structure to represent a 3D point
struct Point3D {
    double x, y, z;
    Point3D(double px = 0, double py = 0, double pz = 0) : x(px), y(py), z(pz) {}
};

// Structure to represent a 2D point (screen coordinates)
struct Point2D {
    int x, y;
    Point2D(int px = 0, int py = 0) : x(px), y(py) {}
};

// Forward declaration for renderable face
struct RenderableFace;

enum class GameState {
    PLAYING,
    MENU,
    SHOP,
    ACHIEVEMENTS,
    LEADERBOARD,
    PAUSED
};

class RubiksCubeGUI {
private:
    RubiksCube* cube;
    GameData* gameData;
    HWND hwnd;
    
    // Game state
    GameState currentState;
    time_t solveStartTime;
    time_t currentTime;
    bool isSolving;
    int sessionMoves;
    
    // Rotation angles for 3D view
    double angleX;
    double angleY;
    
    // Mouse tracking
    bool isDragging;
    POINT lastMousePos;
    
    // Animation
    bool isAnimating;
    Face animatingFace;
    bool animatingClockwise;
    double animationAngle;
    const double animationSpeed = 10.0;
    
    // Pending move queue for animations
    std::vector<std::pair<Face, bool>> moveQueue;
    
    // Button rectangles
    RECT shopButton;
    RECT achievementsButton;
    RECT leaderboardButton;
    RECT menuButton;
    RECT shuffleButton;
    RECT resetButton;
    RECT hintButton;
    
    // Stats panel
    RECT statsPanel;
    RECT timerRect;
    RECT movesRect;
    
    // UI dimensions
    int windowWidth;
    int windowHeight;
    
    // Helper functions
    Point2D project3D(const Point3D& p3d);
    Point3D rotateX(const Point3D& p, double angle);
    Point3D rotateY(const Point3D& p, double angle);
    Point3D rotateZ(const Point3D& p, double angle);
    Point3D applyFaceRotation(const Point3D& p, Face face, double angle);
    bool shouldRotateWithFace(int face, int row, int col, Face rotatingFace);
    COLORREF getWinColor(Color c, CubeSkin* skin);
    bool prepareCubeFace(int face, int row, int col, const Point3D& center, double size, RenderableFace& renderFace, bool applyAnimation = false);
    void drawButton(HDC hdc, RECT rect, const std::string& text, bool hover, COLORREF bgColor = RGB(70, 130, 220));
    void drawCube(HDC hdc);
    void drawUI(HDC hdc);
    void drawGameUI(HDC hdc);
    void drawStatsPanel(HDC hdc);
    void drawMenuUI(HDC hdc, const std::string& menuTitle);
    void drawShop(HDC hdc);
    void drawAchievements(HDC hdc);
    void drawLeaderboard(HDC hdc);
    void drawNotification(HDC hdc, const std::string& message);
    bool isPointInRect(POINT pt, RECT rect);
    void queueMove(Face face, bool clockwise);
    void processNextMove();
    void checkForSolve();
    void resetTimer();
    std::string formatTime(int seconds);
    
    // Notification system
    std::string notificationMessage;
    time_t notificationTime;
    
public:
    RubiksCubeGUI(HWND window, RubiksCube* rubiksCube, GameData* data);
    
    void onPaint(HDC hdc);
    void onMouseMove(int x, int y);
    void onMouseDown(int x, int y);
    void onMouseUp(int x, int y);
    void onKeyPress(WPARAM key);
    void onTimer();
    
    void startAnimation(Face face, bool clockwise);
    bool getIsAnimating() const { return isAnimating; }
    
    void setWindowSize(int width, int height) {
        windowWidth = width;
        windowHeight = height;
        updateButtonPositions();
    }
    
    void updateButtonPositions();
    void setState(GameState state);
    void showNotification(const std::string& message);
    
    GameData* getGameData() { return gameData; }
};

#endif // RUBIKSCUBEGUI_H
