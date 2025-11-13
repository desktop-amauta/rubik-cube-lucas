# ?? Technical Documentation - RubikCubeLucas

## Architecture Overview

### System Architecture

```
???????????????????????????????????????????????????????
?                  WinMain.cpp                        ?
?              (Entry Point & Window)                 ?
???????????????????????????????????????????????????????
             ?                        ?
    ???????????????????      ????????????????????
    ? RubiksCubeGUI   ?      ?   GameData       ?
    ? (Rendering)     ?      ? (Progression)    ?
    ???????????????????      ????????????????????
             ?
    ???????????????????
    ?  RubiksCube     ?
    ?  (Core Logic)   ?
    ???????????????????
```

## Core Components

### 1. WinMain.cpp
**Purpose**: Application entry point and Windows message handling

**Key Responsibilities**:
- Window creation and management
- Message loop processing
- Double buffering setup
- Timer management (60 FPS)
- Input handling (mouse & keyboard)

**Important Functions**:
```cpp
int WINAPI WinMain(...)          // Entry point
LRESULT CALLBACK WndProc(...)    // Message handler
void InitializeDoubleBuffering() // Graphics setup
```

### 2. RubiksCube.h/cpp
**Purpose**: Core Rubik's Cube logic and state management

**Data Structures**:
```cpp
Color faces[6][3][3]  // 6 faces, each 3x3 grid
```

**Face Indices**:
- 0 = UP (White)
- 1 = DOWN (Yellow)
- 2 = LEFT (Blue)
- 3 = RIGHT (Green)
- 4 = FRONT (Red)
- 5 = BACK (Orange)

**Key Methods**:
- `rotateU/D/L/R/F/B(bool clockwise)` - Face rotations
- `rotateFaceClockwise(Face)` - 90° CW rotation
- `rotateFaceCounterClockwise(Face)` - 90° CCW rotation
- `isSolved()` - Check if cube is solved
- `shuffle(int moves)` - Randomize cube
- `reset()` - Return to solved state

### 3. RubiksCubeGUI.h/cpp
**Purpose**: 3D rendering, animations, and user interface

**3D Rendering Pipeline**:
```
1. prepareCubeFace()     ? Calculate 3D positions
2. applyFaceRotation()   ? Apply animation transforms
3. rotateX/Y()           ? Apply camera rotation
4. project3D()           ? Project to 2D screen
5. Depth sort            ? Painter's algorithm
6. drawCube()            ? Render polygons
```

**Key Data Structures**:
```cpp
struct Point3D {
    double x, y, z;
};

struct RenderableFace {
    POINT points[4];    // Screen coordinates
    COLORREF color;     // RGB color
    double avgZ;        // Depth for sorting
};
```

**Animation System**:
```cpp
bool isAnimating;           // Animation active?
Face animatingFace;         // Which face is rotating
double animationAngle;      // Current angle (0-90°)
const double animationSpeed = 10.0;  // Degrees per frame
```

**Move Queue System**:
```cpp
std::vector<std::pair<Face, bool>> moveQueue;
void queueMove(Face, bool clockwise);
void processNextMove();
```

### 4. GameData.h/cpp
**Purpose**: Game progression, monetization, and persistence

**Data Models**:
```cpp
struct CubeSkin {
    string id, name, description;
    int price;
    bool unlocked;
    unsigned int colorWhite, colorYellow, ...;
};

struct Achievement {
    string id, name, description;
    int reward, progress, target;
    bool unlocked;
};

struct PlayerStats {
    int totalSolves, bestMoves, bestTime;
    int coins, premiumCurrency;
    string currentSkin;
};
```

**Save System**:
- Format: Plain text
- File: `rubikscube_data.dat`
- Auto-save on significant events

## Graphics Engine Details

### 3D Coordinate System

```
       Y (Up)
       ?
       ?
       ???????? X (Right)
      ?
     ?
    Z (Front)
```

### Perspective Projection

```cpp
Point2D project3D(const Point3D& p3d) {
    double fov = 800.0;
    double distance = 600.0;
    double factor = fov / (distance - p3d.z);
    
    int screenX = p3d.x * factor + windowWidth/2;
    int screenY = p3d.y * factor + windowHeight/2 - 50;
    
    return Point2D(screenX, screenY);
}
```

### Face Culling

Uses dot product for backface culling:
```cpp
double dot = normal.x * viewDir.x + 
             normal.y * viewDir.y + 
             normal.z * viewDir.z;

if (dot <= 0) return false;  // Back-facing, don't draw
```

### Depth Sorting

Painter's Algorithm implementation:
```cpp
std::sort(facesToRender.begin(), facesToRender.end(), 
    [](const RenderableFace& a, const RenderableFace& b) {
        return a.avgZ < b.avgZ;  // Back to front
    });
```

### Dynamic Lighting

```cpp
double lighting = (dot / sqrt(dot*dot + 1)) * 0.3 + 0.7;
int r = GetRValue(color) * lighting;
int g = GetGValue(color) * lighting;
int b = GetBValue(color) * lighting;
```

## Animation System

### Face Rotation Animation

**Transform Sequence**:
1. Translate face to origin
2. Apply rotation (0-90°)
3. Translate back to position

**Example (UP face)**:
```cpp
Point3D temp = p;
temp.y += cubeSize * 1.5;        // Move to origin
temp = rotateY(temp, -angle);    // Rotate
temp.y -= cubeSize * 1.5;        // Move back
```

### Layer Detection

Determines which cubelets rotate with each face:
```cpp
bool shouldRotateWithFace(int face, int row, int col, Face rotatingFace)
```

**Logic**:
- If cubelet is ON the rotating face ? rotate
- If cubelet is on the EDGE of rotating layer ? rotate
- Otherwise ? don't rotate

## Performance Optimizations

### 1. Double Buffering
- Eliminates screen flicker
- Draws to memory DC first
- Single BitBlt to screen

### 2. Backface Culling
- Only draws front-facing polygons
- ~50% reduction in polygons drawn

### 3. Move Queue
- Buffers rapid key presses
- Prevents animation conflicts
- Smooth sequential execution

### 4. Selective Redraws
- Timer updates only stats panel
- Full redraw only on animation

## Data Flow

### Move Execution Flow

```
User Input (Key/Click)
    ?
queueMove() - Add to queue
    ?
processNextMove() - Start animation
    ?
onTimer() - Update animation (60 FPS)
    ?
prepareCubeFace() - Calculate positions
    ?
drawCube() - Render frame
    ?
Animation complete (90°)
    ?
Apply move to cube logic
    ?
Check if solved ? Update GameData
    ?
Process next queued move (if any)
```

### Save/Load Flow

```
Game Event (solve, purchase, etc.)
    ?
GameData::saveToFile()
    ?
Write to rubikscube_data.dat
    ??? Player Stats
    ??? Unlocked Skins
    ??? Achievement Progress
    ??? Leaderboard Entries
    ??? Daily Challenge Status
```

## Algorithms

### Cube Rotation Algorithm

**Face Rotation (Clockwise)**:
```
Original:     After 90° CW:
0 1 2         6 3 0
3 4 5    ?    7 4 1
6 7 8         8 5 2
```

**Implementation**:
```cpp
for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
        faces[f][i][j] = temp[2-j][i];
    }
}
```

### Edge Rotation

When rotating a face, adjacent edges also rotate:

**Example - UP face rotation**:
```
FRONT top ? RIGHT top ? BACK top ? LEFT top ? FRONT top
```

## Memory Management

### Static Memory
- Cube state: `6 × 3 × 3 × sizeof(Color)` ? 216 bytes
- Render faces: ~54 × `sizeof(RenderableFace)` ? 2KB

### Dynamic Memory
- Move queue: `std::vector<pair<Face, bool>>`
- Face rendering: `std::vector<RenderableFace>`
- GameData collections: `std::map<string, CubeSkin/Achievement>`

### Cleanup
All dynamic memory freed in WinMain cleanup:
```cpp
delete g_gui;
delete g_cube;
delete g_gameData;
```

## Threading Model

**Single-threaded application**:
- Main thread handles UI, rendering, and logic
- Timer triggers updates at 60 FPS
- No race conditions or synchronization needed

## File Format

### Save File Structure (rubikscube_data.dat)

```
STATS
PlayerName
TotalSolves
BestMoves
BestTime
TotalMoves
TotalPlayTime
Coins
PremiumCurrency
CurrentSkin
SKINS
skin_id_1
skin_id_2
END
ACHIEVEMENTS
achievement_id progress unlocked
END
LEADERBOARD
name|moves|time|timestamp
END
DAILY
seed completed date
END
```

## Extension Points

### Adding New Features

**New Cube Size (e.g., 4x4)**:
1. Modify `RubiksCube` to support variable size
2. Update rendering to handle more cubelets
3. Adjust rotation logic for center slices

**New Animation Types**:
1. Add to `applyFaceRotation()`
2. Implement new rotation axis
3. Update `shouldRotateWithFace()` logic

**Online Features**:
1. Add networking library
2. Implement server communication
3. Update `GameData` for cloud sync

## Build Configuration

### Compiler Flags

```batch
/EHsc        # Enable C++ exception handling
/std:c++14   # Use C++14 standard
/O2          # Optimize for speed
```

### Linker Options

```batch
/SUBSYSTEM:WINDOWS  # Windows application
/link user32.lib    # Windows API
/link gdi32.lib     # Graphics
```

## Debugging Tips

### Common Issues

**1. Cube appears inverted**
- Check face winding order in `prepareCubeFace()`
- Verify rotation matrix calculations

**2. Animation glitches**
- Check `shouldRotateWithFace()` logic
- Verify move queue is processed correctly

**3. Depth sorting errors**
- Verify `avgZ` calculation
- Check sort comparator function

### Debug Visualization

Add debug output:
```cpp
#ifdef _DEBUG
    char debug[256];
    sprintf(debug, "Face: %d, AvgZ: %.2f\n", face, avgZ);
    OutputDebugStringA(debug);
#endif
```

## Performance Metrics

- **Frame Rate**: 60 FPS (16.67ms per frame)
- **Render Time**: ~5-10ms per frame
- **Faces Rendered**: ~27 visible faces (of 54 total)
- **Memory Usage**: ~2MB total
- **Save File Size**: ~5-20KB

---

**Last Updated**: 2024-11-13
**Version**: 1.0.0
