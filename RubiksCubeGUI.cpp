#include "RubiksCubeGUI.h"
#include <cmath>
#include <algorithm>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Structure to hold a renderable face with depth
struct RenderableFace {
    POINT points[4];
    COLORREF color;
    double avgZ;  // Average Z for depth sorting
    
    // Constructor
    RenderableFace() : avgZ(0), color(RGB(0,0,0)) {
        for (int i = 0; i < 4; i++) {
            points[i].x = 0;
            points[i].y = 0;
        }
    }
};

RubiksCubeGUI::RubiksCubeGUI(HWND window, RubiksCube* rubiksCube, GameData* data)
    : hwnd(window), cube(rubiksCube), gameData(data), 
      currentState(GameState::PLAYING), solveStartTime(0), currentTime(0),
      isSolving(false), sessionMoves(0),
      angleX(-25.0), angleY(35.0), isDragging(false), isAnimating(false), 
      animationAngle(0.0), windowWidth(800), windowHeight(600),
      notificationTime(0) {
    updateButtonPositions();
    moveQueue.clear();
    resetTimer();
}

void RubiksCubeGUI::updateButtonPositions() {
    int buttonWidth = 100;
    int buttonHeight = 35;
    int spacing = 10;
    int startY = windowHeight - 50;
    
    // Stats panel (top right corner)
    int panelWidth = 200;
    int panelHeight = 120;
    statsPanel.left = windowWidth - panelWidth - 10;
    statsPanel.top = 10;  // Changed from 60 to 10 - move to top
    statsPanel.right = windowWidth - 10;
    statsPanel.bottom = statsPanel.top + panelHeight;
    
    timerRect.left = statsPanel.left + 10;
    timerRect.top = statsPanel.top + 10;
    timerRect.right = statsPanel.right - 10;
    timerRect.bottom = timerRect.top + 50;
    
    movesRect.left = statsPanel.left + 10;
    movesRect.top = timerRect.bottom + 10;
    movesRect.right = statsPanel.right - 10;
    movesRect.bottom = movesRect.top + 40;
    
    // Top bar buttons (shop, achievements, leaderboard, menu)
    shopButton.left = 10;
    shopButton.top = 10;
    shopButton.right = shopButton.left + 80;
    shopButton.bottom = shopButton.top + 30;
    
    achievementsButton.left = 100;
    achievementsButton.top = 10;
    achievementsButton.right = achievementsButton.left + 100;
    achievementsButton.bottom = achievementsButton.top + 30;
    
    leaderboardButton.left = 210;
    leaderboardButton.top = 10;
    leaderboardButton.right = leaderboardButton.left + 100;
    leaderboardButton.bottom = leaderboardButton.top + 30;
    
    menuButton.left = 320;
    menuButton.top = 10;
    menuButton.right = menuButton.left + 80;
    menuButton.bottom = menuButton.top + 30;
    
    // Bottom control buttons
    shuffleButton.left = 20;
    shuffleButton.top = startY;
    shuffleButton.right = shuffleButton.left + buttonWidth;
    shuffleButton.bottom = shuffleButton.top + buttonHeight;
    
    resetButton.left = shuffleButton.right + spacing;
    resetButton.top = startY;
    resetButton.right = resetButton.left + buttonWidth;
    resetButton.bottom = resetButton.top + buttonHeight;
    
    hintButton.left = resetButton.right + spacing;
    hintButton.top = startY;
    hintButton.right = hintButton.left + buttonWidth;
    hintButton.bottom = hintButton.top + buttonHeight;
}

Point2D RubiksCubeGUI::project3D(const Point3D& p3d) {
    // Improved perspective projection
    double fov = 800.0;
    double distance = 600.0;  // Camera distance from cube
    
    double factor = fov / (distance - p3d.z);  // Changed from + to -
    
    int screenX = static_cast<int>(p3d.x * factor) + windowWidth / 2;
    int screenY = static_cast<int>(p3d.y * factor) + windowHeight / 2 - 50;
    
    return Point2D(screenX, screenY);
}

Point3D RubiksCubeGUI::rotateX(const Point3D& p, double angle) {
    double rad = angle * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);
    
    return Point3D(
        p.x,
        p.y * cosA - p.z * sinA,
        p.y * sinA + p.z * cosA
    );
}

Point3D RubiksCubeGUI::rotateY(const Point3D& p, double angle) {
    double rad = angle * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);
    
    return Point3D(
        p.x * cosA + p.z * sinA,
        p.y,
        -p.x * sinA + p.z * cosA
    );
}

Point3D RubiksCubeGUI::rotateZ(const Point3D& p, double angle) {
    double rad = angle * M_PI / 180.0;
    double cosA = cos(rad);
    double sinA = sin(rad);
    
    return Point3D(
        p.x * cosA - p.y * sinA,
        p.x * sinA + p.y * cosA,
        p.z
    );
}

COLORREF RubiksCubeGUI::getWinColor(Color c, CubeSkin* skin) {
    if (skin) {
        switch (c) {
            case Color::WHITE:  return skin->colorWhite;
            case Color::YELLOW: return skin->colorYellow;
            case Color::RED:    return skin->colorRed;
            case Color::ORANGE: return skin->colorOrange;
            case Color::GREEN:  return skin->colorGreen;
            case Color::BLUE:   return skin->colorBlue;
            default:            return RGB(128, 128, 128);
        }
    }
    
    // Default colors
    switch (c) {
        case Color::WHITE:  return RGB(255, 255, 255);
        case Color::YELLOW: return RGB(255, 220, 0);
        case Color::RED:    return RGB(220, 20, 20);
        case Color::ORANGE: return RGB(255, 140, 0);
        case Color::GREEN:  return RGB(0, 180, 0);
        case Color::BLUE:   return RGB(0, 80, 200);
        default:            return RGB(128, 128, 128);
    }
}

// Calculate face normal vector
Point3D calculateNormal(const Point3D& p1, const Point3D& p2, const Point3D& p3) {
    // Two edge vectors
    Point3D v1(p2.x - p1.x, p2.y - p1.y, p2.z - p1.z);
    Point3D v2(p3.x - p1.x, p3.y - p1.y, p3.z - p1.z);
    
    // Cross product
    Point3D normal(
        v1.y * v2.z - v1.z * v2.y,
        v1.z * v2.x - v1.x * v2.z,
        v1.x * v2.y - v1.y * v2.x
    );
    
    return normal;
}

// Apply rotation around face axis for animation
Point3D RubiksCubeGUI::applyFaceRotation(const Point3D& p, Face face, double angle) {
    Point3D result = p;
    double cubeSize = 40.0;
    
    switch (face) {
        case Face::UP:    // Rotate around Y-axis at y = -1.5*cubeSize
            {
                Point3D temp = p;
                temp.y += cubeSize * 1.5;  // Translate to origin
                temp = rotateY(temp, -angle);
                temp.y -= cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
            
        case Face::DOWN:  // Rotate around Y-axis at y = +1.5*cubeSize
            {
                Point3D temp = p;
                temp.y -= cubeSize * 1.5;  // Translate to origin
                temp = rotateY(temp, angle);
                temp.y += cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
            
        case Face::LEFT:  // Rotate around X-axis at x = -1.5*cubeSize
            {
                Point3D temp = p;
                temp.x += cubeSize * 1.5;  // Translate to origin
                temp = rotateZ(temp, -angle);  // Z-axis for left/right rotation
                temp.x -= cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
            
        case Face::RIGHT: // Rotate around X-axis at x = +1.5*cubeSize
            {
                Point3D temp = p;
                temp.x -= cubeSize * 1.5;  // Translate to origin
                temp = rotateZ(temp, angle);  // Z-axis for left/right rotation
                temp.x += cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
            
        case Face::FRONT: // Rotate around Z-axis at z = +1.5*cubeSize
            {
                Point3D temp = p;
                temp.z -= cubeSize * 1.5;  // Translate to origin
                temp = rotateZ(temp, angle);
                temp.z += cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
            
        case Face::BACK:  // Rotate around Z-axis at z = -1.5*cubeSize
            {
                Point3D temp = p;
                temp.z += cubeSize * 1.5;  // Translate to origin
                temp = rotateZ(temp, -angle);
                temp.z -= cubeSize * 1.5;  // Translate back
                result = temp;
            }
            break;
    }
    
    return result;
}

// Determine if a cubelet should rotate with the animating face
bool RubiksCubeGUI::shouldRotateWithFace(int face, int row, int col, Face rotatingFace) {
    int faceIdx = static_cast<int>(rotatingFace);
    
    // Check if this cubelet is part of the rotating face
    if (face == faceIdx) {
        return true;  // All cubelets on the rotating face move
    }
    
    // Check edge cubelets that are part of the rotating layer
    // Fixed logic for proper layer detection
    switch (rotatingFace) {
        case Face::UP:    // Row 0 of side faces (top row)
            if (face >= 2 && face <= 5 && row == 0) return true;
            break;
            
        case Face::DOWN:  // Row 2 of side faces (bottom row)
            if (face >= 2 && face <= 5 && row == 2) return true;
            break;
            
        case Face::LEFT:  // Col 0 of front, back, up, down faces
            if ((face == 0 || face == 1 || face == 4 || face == 5) && col == 0) return true;
            break;
            
        case Face::RIGHT: // Col 2 of front, back, up, down faces
            if ((face == 0 || face == 1 || face == 4 || face == 5) && col == 2) return true;
            break;
            
        case Face::FRONT: // Bottom row of UP, top row of DOWN, right col of LEFT, left col of RIGHT
            if ((face == 0 && row == 2) || 
                (face == 1 && row == 0) || 
                (face == 2 && col == 2) || 
                (face == 3 && col == 0)) return true;
            break;
            
        case Face::BACK:  // Top row of UP, bottom row of DOWN, left col of LEFT, right col of RIGHT
            if ((face == 0 && row == 0) || 
                (face == 1 && row == 2) || 
                (face == 2 && col == 0) || 
                (face == 3 && col == 2)) return true;
            break;
    }
    
    return false;
}

bool RubiksCubeGUI::prepareCubeFace(int face, int row, int col, const Point3D& center, double size, RenderableFace& renderFace, bool applyAnimation) {
    // Get the color from the cube
    Color faceColor = cube->getFaceColor(face, row, col);
    CubeSkin* currentSkin = gameData ? gameData->getCurrentSkin() : nullptr;
    COLORREF color = getWinColor(faceColor, currentSkin);

    // Calculate corners of the small cube face
    double s = size * 0.98;  // Almost full size - just tiny gaps for black lines
    Point3D corners[4];
    
    // Calculate the position offset for this cubelet within its face
    double offsetX = (col - 1) * size;  // -size, 0, +size
    double offsetY = (row - 1) * size;  // -size, 0, +size
    
    // Define corners based on which face we're drawing
    // Using proper cube geometry: each face is on the surface of the cube
    
    if (face == 0) { // UP - White (Y = -1.5*size, top face)
        // Top face looks down along -Y axis
        corners[0] = Point3D(offsetX - s/2, -size*1.5, offsetY - s/2);
        corners[1] = Point3D(offsetX + s/2, -size*1.5, offsetY - s/2);
        corners[2] = Point3D(offsetX + s/2, -size*1.5, offsetY + s/2);
        corners[3] = Point3D(offsetX - s/2, -size*1.5, offsetY + s/2);
        
    } else if (face == 1) { // DOWN - Yellow (Y = +1.5*size, bottom face)
        // Bottom face looks up along +Y axis
        corners[0] = Point3D(offsetX - s/2, size*1.5, offsetY + s/2);
        corners[1] = Point3D(offsetX + s/2, size*1.5, offsetY + s/2);
        corners[2] = Point3D(offsetX + s/2, size*1.5, offsetY - s/2);
        corners[3] = Point3D(offsetX - s/2, size*1.5, offsetY - s/2);
        
    } else if (face == 2) { // LEFT - Blue (X = -1.5*size, left face)
        // Left face looks right along +X axis
        corners[0] = Point3D(-size*1.5, offsetY - s/2, offsetX - s/2);
        corners[1] = Point3D(-size*1.5, offsetY - s/2, offsetX + s/2);
        corners[2] = Point3D(-size*1.5, offsetY + s/2, offsetX + s/2);
        corners[3] = Point3D(-size*1.5, offsetY + s/2, offsetX - s/2);
        
    } else if (face == 3) { // RIGHT - Green (X = +1.5*size, right face)
        // Right face looks left along -X axis
        corners[0] = Point3D(size*1.5, offsetY - s/2, offsetX + s/2);
        corners[1] = Point3D(size*1.5, offsetY - s/2, offsetX - s/2);
        corners[2] = Point3D(size*1.5, offsetY + s/2, offsetX - s/2);
        corners[3] = Point3D(size*1.5, offsetY + s/2, offsetX + s/2);
        
    } else if (face == 4) { // FRONT - Red (Z = +1.5*size, front face)
        // Front face looks back along -Z axis
        corners[0] = Point3D(offsetX - s/2, offsetY - s/2, size*1.5);
        corners[1] = Point3D(offsetX + s/2, offsetY - s/2, size*1.5);
        corners[2] = Point3D(offsetX + s/2, offsetY + s/2, size*1.5);
        corners[3] = Point3D(offsetX - s/2, offsetY + s/2, size*1.5);
        
    } else { // BACK - Orange (Z = -1.5*size, back face)
        // Back face looks forward along +Z axis
        corners[0] = Point3D(offsetX + s/2, offsetY - s/2, -size*1.5);
        corners[1] = Point3D(offsetX - s/2, offsetY - s/2, -size*1.5);
        corners[2] = Point3D(offsetX - s/2, offsetY + s/2, -size*1.5);
        corners[3] = Point3D(offsetX + s/2, offsetY + s/2, -size*1.5);
    }
    
    // Apply rotations
    Point3D rotatedCorners[4];
    renderFace.avgZ = 0;
    for (int i = 0; i < 4; i++) {
        Point3D p = corners[i];
        
        // Apply face rotation animation if active
        if (applyAnimation && isAnimating && shouldRotateWithFace(face, row, col, animatingFace)) {
            double rotAngle = animatingClockwise ? animationAngle : -animationAngle;
            p = applyFaceRotation(p, animatingFace, rotAngle);
        }
        
        rotatedCorners[i] = rotateX(p, angleX);
        rotatedCorners[i] = rotateY(rotatedCorners[i], angleY);
        renderFace.avgZ += rotatedCorners[i].z;
    }
    renderFace.avgZ /= 4.0;
    
    // Calculate normal for backface culling
    Point3D normal = calculateNormal(rotatedCorners[0], rotatedCorners[1], rotatedCorners[2]);
    
    // Calculate center of face for view direction
    Point3D faceCenter(
        (rotatedCorners[0].x + rotatedCorners[2].x) / 2.0,
        (rotatedCorners[0].y + rotatedCorners[2].y) / 2.0,
        (rotatedCorners[0].z + rotatedCorners[2].z) / 2.0
    );
    
    // View direction (camera is at 0,0,600 looking at 0,0,0)
    Point3D viewDir(
        -faceCenter.x,
        -faceCenter.y,
        600.0 - faceCenter.z
    );
    
    // Dot product to determine if face is visible
    double dot = normal.x * viewDir.x + normal.y * viewDir.y + normal.z * viewDir.z;
    
    // Only prepare front-facing polygons
    if (dot <= 0) {
        return false;  // Backface culling
    }
    
    // Project to 2D
    Point2D screenPoints[4];
    for (int i = 0; i < 4; i++) {
        screenPoints[i] = project3D(rotatedCorners[i]);
        renderFace.points[i].x = screenPoints[i].x;
        renderFace.points[i].y = screenPoints[i].y;
    }
    
    // Add simple shading based on face normal
    double lighting = (dot / sqrt(dot * dot + 1)) * 0.3 + 0.7;
    int r = static_cast<int>(GetRValue(color) * lighting);
    int g = static_cast<int>(GetGValue(color) * lighting);
    int b = static_cast<int>(GetBValue(color) * lighting);
    renderFace.color = RGB(r, g, b);
    
    return true;  // Face should be rendered
}

void RubiksCubeGUI::drawCube(HDC hdc) {
    double cubeSize = 40.0;  // Size of each cubelet
    
    // Collect all visible faces with their depth
    std::vector<RenderableFace> facesToRender;
    
    // Prepare all 54 small faces (6 faces × 9 squares)
    // The center parameter is now just used for offsetX/offsetY calculations
    for (int face = 0; face < 6; face++) {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                Point3D center(0, 0, 0);  // Not used anymore - offsets calculated in prepareCubeFace
                
                RenderableFace renderFace;
                if (prepareCubeFace(face, row, col, center, cubeSize, renderFace, true)) {  // Enable animation
                    facesToRender.push_back(renderFace);
                }
            }
        }
    }
    
    // Sort faces by depth (furthest first - painter's algorithm)
    std::sort(facesToRender.begin(), facesToRender.end(), 
              [](const RenderableFace& a, const RenderableFace& b) {
                  return a.avgZ < b.avgZ;  // Draw back to front
              });
    
    // Draw all faces in sorted order
    for (size_t i = 0; i < facesToRender.size(); i++) {
        const RenderableFace& face = facesToRender[i];
        
        HBRUSH brush = CreateSolidBrush(face.color);
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(20, 20, 20));
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        
        Polygon(hdc, face.points, 4);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(brush);
        DeleteObject(pen);
    }
}

void RubiksCubeGUI::drawButton(HDC hdc, RECT rect, const std::string& text, bool hover, COLORREF bgColor) {
    COLORREF buttonColor = hover ? RGB(100, 150, 255) : bgColor;
    HBRUSH brush = CreateSolidBrush(buttonColor);
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(30, 60, 120));
    
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    
    RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, 10, 10);
    
    SetTextColor(hdc, RGB(255, 255, 255));
    SetBkMode(hdc, TRANSPARENT);
    
    HFONT font = CreateFontA(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, font);
    
    DrawTextA(hdc, text.c_str(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(font);
    DeleteObject(brush);
    DeleteObject(pen);
}

void RubiksCubeGUI::drawUI(HDC hdc) {
    // Draw title
    RECT titleRect = {10, 50, 400, 90};
    SetTextColor(hdc, RGB(0, 0, 0));
    SetBkMode(hdc, TRANSPARENT);
    
    HFONT titleFont = CreateFontA(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    
    DrawTextA(hdc, "RubikCubeLucas 3D", -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    
    // Draw instructions
    HFONT infoFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
    SelectObject(hdc, infoFont);
    
    RECT instRect = {10, 95, 400, 140};
    SetTextColor(hdc, RGB(80, 80, 80));
    const char* instructions = "U/D/L/R/F/B - Rotate | Shift - Counter-clockwise\nDrag mouse to rotate view";
    DrawTextA(hdc, instructions, -1, &instRect, DT_LEFT | DT_TOP | DT_WORDBREAK);
    
    // Draw buttons
    drawButton(hdc, shuffleButton, "Shuffle", false);
    drawButton(hdc, resetButton, "Reset", false);
    drawButton(hdc, hintButton, "Check", false);
    
    // Draw solved status
    if (cube->isSolved()) {
        RECT solvedRect = {windowWidth / 2 - 150, windowHeight - 120, windowWidth / 2 + 150, windowHeight - 80};
        SetTextColor(hdc, RGB(0, 180, 0));
        HFONT bigFont = CreateFontA(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                   DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
        SelectObject(hdc, bigFont);
        DrawTextA(hdc, "SOLVED!", -1, &solvedRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(bigFont);
    }
    
    DeleteObject(titleFont);
    DeleteObject(infoFont);
}

void RubiksCubeGUI::onPaint(HDC hdc) {
    drawCube(hdc);
    drawUI(hdc);
    drawStatsPanel(hdc);
}

void RubiksCubeGUI::onMouseMove(int x, int y) {
    if (isDragging) {
        int dx = x - lastMousePos.x;
        int dy = y - lastMousePos.y;
        
        angleY += dx * 0.5;
        angleX += dy * 0.5;
        
        // Clamp angles for better control
        if (angleX > 90) angleX = 90;
        if (angleX < -90) angleX = -90;
        
        lastMousePos.x = x;
        lastMousePos.y = y;
        
        InvalidateRect(hwnd, NULL, TRUE);
    }
}

void RubiksCubeGUI::onMouseDown(int x, int y) {
    POINT pt = {x, y};
    
    if (isPointInRect(pt, shuffleButton)) {
        // Clear any pending moves
        moveQueue.clear();
        isAnimating = false;
        
        cube->shuffle(20);
        resetTimer();  // Reset timer when shuffling
        InvalidateRect(hwnd, NULL, TRUE);
    } else if (isPointInRect(pt, resetButton)) {
        // Clear any pending moves
        moveQueue.clear();
        isAnimating = false;
        
        cube->reset();
        resetTimer();  // Reset timer when resetting
        InvalidateRect(hwnd, NULL, TRUE);
    } else if (isPointInRect(pt, hintButton)) {
        if (cube->isSolved()) {
            MessageBoxA(hwnd, "Congratulations! The cube is solved!", "Success!", MB_OK | MB_ICONINFORMATION);
        } else {
            MessageBoxA(hwnd, "Keep trying! The cube is not solved yet.", "Info", MB_OK | MB_ICONINFORMATION);
        }
    } else {
        isDragging = true;
        lastMousePos.x = x;
        lastMousePos.y = y;
    }
}

void RubiksCubeGUI::onMouseUp(int x, int y) {
    isDragging = false;
}

bool RubiksCubeGUI::isPointInRect(POINT pt, RECT rect) {
    return pt.x >= rect.left && pt.x <= rect.right &&
           pt.y >= rect.top && pt.y <= rect.bottom;
}

void RubiksCubeGUI::onKeyPress(WPARAM key) {
    bool shift = GetKeyState(VK_SHIFT) & 0x8000;
    
    Face face;
    bool clockwise = !shift;
    bool validMove = false;
    
    switch (key) {
        case 'U':
            face = Face::UP;
            validMove = true;
            break;
        case 'D':
            face = Face::DOWN;
            validMove = true;
            break;
        case 'L':
            face = Face::LEFT;
            validMove = true;
            break;
        case 'R':
            face = Face::RIGHT;
            validMove = true;
            break;
        case 'F':
            face = Face::FRONT;
            validMove = true;
            break;
        case 'B':
            face = Face::BACK;
            validMove = true;
            break;
        default:
            return;
    }
    
    if (validMove) {
        queueMove(face, clockwise);
    }
}

void RubiksCubeGUI::queueMove(Face face, bool clockwise) {
    moveQueue.push_back(std::make_pair(face, clockwise));
    
    // If not currently animating, start the first move
    if (!isAnimating && !moveQueue.empty()) {
        processNextMove();
    }
}

void RubiksCubeGUI::processNextMove() {
    if (moveQueue.empty()) {
        isAnimating = false;
        return;
    }
    
    // Get the next move from the queue
    std::pair<Face, bool> nextMove = moveQueue.front();
    moveQueue.erase(moveQueue.begin());
    
    // Start animating this move
    startAnimation(nextMove.first, nextMove.second);
}

void RubiksCubeGUI::onTimer() {
    // Update timer display
    if (isSolving) {
        InvalidateRect(hwnd, &statsPanel, FALSE);  // Only redraw stats panel
    }
    
    if (isAnimating) {
        animationAngle += animationSpeed;
        
        if (animationAngle >= 90.0) {
            // Animation complete - apply the move to the cube
            switch (animatingFace) {
                case Face::UP:    cube->rotateU(animatingClockwise); break;
                case Face::DOWN:  cube->rotateD(animatingClockwise); break;
                case Face::LEFT:  cube->rotateL(animatingClockwise); break;
                case Face::RIGHT: cube->rotateR(animatingClockwise); break;
                case Face::FRONT: cube->rotateF(animatingClockwise); break;
                case Face::BACK:  cube->rotateB(animatingClockwise); break;
            }
            
            sessionMoves++;
            
            isAnimating = false;
            animationAngle = 0.0;
            
            // Check if solved
            if (cube->isSolved()) {
                isSolving = false;
                time_t solveTime = time(nullptr) - solveStartTime;
                if (gameData) {
                    gameData->recordSolve(cube->getMoveCount(), static_cast<int>(solveTime));
                }
            }
            
            // Process next move in queue
            if (!moveQueue.empty()) {
                processNextMove();
            }
        }
        
        InvalidateRect(hwnd, NULL, TRUE);
    }
}

void RubiksCubeGUI::startAnimation(Face face, bool clockwise) {
    isAnimating = true;
    animatingFace = face;
    animatingClockwise = clockwise;
    animationAngle = 0.0;
}

void RubiksCubeGUI::resetTimer() {
    solveStartTime = time(nullptr);
    currentTime = 0;
    isSolving = true;
    sessionMoves = 0;
}

std::string RubiksCubeGUI::formatTime(int seconds) {
    int mins = seconds / 60;
    int secs = seconds % 60;
    char buffer[32];
    sprintf_s(buffer, "%02d:%02d", mins, secs);
    return std::string(buffer);
}

void RubiksCubeGUI::drawStatsPanel(HDC hdc) {
    // Draw stats panel background
    HBRUSH panelBrush = CreateSolidBrush(RGB(250, 250, 255));
    HPEN panelPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 150));
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, panelBrush);
    HPEN oldPen = (HPEN)SelectObject(hdc, panelPen);
    
    RoundRect(hdc, statsPanel.left, statsPanel.top, statsPanel.right, statsPanel.bottom, 15, 15);
    
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(panelBrush);
    DeleteObject(panelPen);
    
    // Update current time
    if (isSolving) {
        currentTime = time(nullptr) - solveStartTime;
    }
    
    // Draw timer
    SetTextColor(hdc, RGB(0, 0, 0));
    SetBkMode(hdc, TRANSPARENT);
    
    HFONT timerFont = CreateFontA(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
    HFONT labelFont = CreateFontA(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                  DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
    
    // Timer label (in English)
    HFONT oldFont = (HFONT)SelectObject(hdc, labelFont);
    RECT timerLabelRect = {timerRect.left, timerRect.top, timerRect.right, timerRect.top + 20};
    SetTextColor(hdc, RGB(80, 80, 80));
    DrawTextA(hdc, "TIME", -1, &timerLabelRect, DT_CENTER | DT_TOP | DT_SINGLELINE);
    
    // Timer value
    SelectObject(hdc, timerFont);
    RECT timerValueRect = {timerRect.left, timerRect.top + 20, timerRect.right, timerRect.bottom};
    SetTextColor(hdc, RGB(220, 20, 20));
    std::string timeStr = formatTime(static_cast<int>(currentTime));
    DrawTextA(hdc, timeStr.c_str(), -1, &timerValueRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    // Moves label (in English)
    SelectObject(hdc, labelFont);
    RECT movesLabelRect = {movesRect.left, movesRect.top, movesRect.right, movesRect.top + 15};
    SetTextColor(hdc, RGB(80, 80, 80));
    DrawTextA(hdc, "MOVES", -1, &movesLabelRect, DT_CENTER | DT_TOP | DT_SINGLELINE);
    
    // Moves value
    SelectObject(hdc, timerFont);
    RECT movesValueRect = {movesRect.left, movesRect.top + 15, movesRect.right, movesRect.bottom};
    SetTextColor(hdc, RGB(0, 100, 200));
    std::string movesStr = std::to_string(cube->getMoveCount());
    DrawTextA(hdc, movesStr.c_str(), -1, &movesValueRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(timerFont);
    DeleteObject(labelFont);
}
