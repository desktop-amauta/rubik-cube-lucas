# RubikCubeLucas 3D Game

<div align="center">

![RubikCubeLucas](https://img.shields.io/badge/RubikCubeLucas-3D%20Game-blue)
![C++](https://img.shields.io/badge/C++-14-00599C?logo=c%2B%2B)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?logo=windows)
![License](https://img.shields.io/badge/License-MIT-green)

A fully interactive 3D Rubik's Cube game with stunning graphics, smooth animations, and complete monetization system!

[Features](#features) • [Installation](#installation) • [Controls](#controls) • [Building](#building) • [Screenshots](#screenshots)

</div>

---

## ?? Features

### Core Gameplay
- ? **Real-time 3D rendering** with smooth animations at 60 FPS
- ?? **Official Rubik's Cube colors** (White, Yellow, Red, Orange, Green, Blue)
- ?? **Smooth face rotations** with queue system
- ?? **Live timer and move counter** in elegant stats panel
- ??? **Interactive camera** - drag to rotate view
- ?? **Keyboard controls** for all 6 faces (U/D/L/R/F/B)

### Game Systems
- ?? **Dual currency system** (Coins & Premium Currency)
- ?? **6 unlockable skins** with custom color schemes
- ?? **Achievement system** with rewards
- ?? **Local leaderboard** - Top 100 scores
- ?? **Daily challenges** with bonus rewards
- ?? **Auto-save system** - Never lose progress
- ?? **Detailed statistics** tracking

### Skins Available
1. **Classic** (Free) - Original Rubik's colors
2. **Neon Glow** (500 coins) - Bright neon colors
3. **Pastel Dreams** (300 coins) - Soft pastel palette
4. **Golden Luxury** (1000 coins) - Gold metallic finish
5. **Dark Matter** (400 coins) - Sleek dark theme
6. **Rainbow Party** (800 coins) - Vibrant rainbow

### Achievements
- ?? **First Victory!** - Solve your first cube (100 coins)
- ?? **Speed Cuber** - Complete 10 solves (200 coins)
- ?? **Cube Master** - Complete 100 solves (1000 coins)
- ? **Efficiency Expert** - Solve in under 50 moves (300 coins)
- ? **Dedicated Solver** - Play for 1 hour total (250 coins)
- ?? **Skin Collector** - Unlock 3 different skins (500 coins)

---

## ?? Controls

### Keyboard Controls
| Key | Action | With Shift |
|-----|--------|------------|
| **U** | Rotate Up face clockwise | Counter-clockwise |
| **D** | Rotate Down face clockwise | Counter-clockwise |
| **L** | Rotate Left face clockwise | Counter-clockwise |
| **R** | Rotate Right face clockwise | Counter-clockwise |
| **F** | Rotate Front face clockwise | Counter-clockwise |
| **B** | Rotate Back face clockwise | Counter-clockwise |

### Mouse Controls
- **Left Click + Drag** - Rotate the 3D view
- **Click "Shuffle"** - Randomize the cube (20 moves)
- **Click "Reset"** - Return to solved state
- **Click "Check"** - Verify if cube is solved

---

## ?? Installation

### Prerequisites
- Windows 7 or later
- Visual C++ Redistributable (usually pre-installed)

### Quick Start
1. Download the latest release from [Releases](../../releases)
2. Extract the ZIP file
3. Run `RubikCubeLucas.exe`
4. Start solving!

---

## ??? Building from Source

### Requirements
- **Visual Studio 2019** or later (with C++ desktop development)
- **Windows SDK**
- **C++14** compiler support

### Build Steps

#### Using the Build Script (Recommended)
```batch
# Run the automated build script
build_full_game.bat
```

#### Manual Build
```batch
# Compile the game
cl /EHsc /std:c++14 /O2 ^
   WinMain.cpp ^
   RubiksCube.cpp ^
   RubiksCubeGUI.cpp ^
   GameData.cpp ^
   /link user32.lib gdi32.lib ^
   /SUBSYSTEM:WINDOWS ^
   /OUT:RubikCubeLucas.exe

# Run the game
RubikCubeLucas.exe
```

### Project Structure
```
RubikCubeLucas/
??? src/
?   ??? WinMain.cpp              # Application entry point
?   ??? RubiksCube.h/cpp         # Core cube logic
?   ??? RubiksCubeGUI.h/cpp      # 3D rendering and UI
?   ??? GameData.h/cpp           # Progression system
?   ??? MenuScreen.h             # Menu UI (planned)
??? docs/
?   ??? README.md                # This file
?   ??? GAME_FEATURES.md         # Detailed feature list
??? build_full_game.bat          # Build script
??? .gitignore                   # Git ignore rules
```

---

## ?? Game Tips

### For Beginners
1. **Start with one face** - Try to solve the white face first
2. **Learn basic patterns** - F R U R' U' F' is a useful algorithm
3. **Use the timer** - Track your progress
4. **Practice daily** - Use the daily challenge feature

### For Advanced Players
1. **Optimize moves** - Try to solve in under 50 moves for bonus coins
2. **Speed solve** - Beat your best time
3. **Collect all skins** - Unlock every theme
4. **Master all algorithms** - Learn standard solving methods

---

## ?? Technical Details

### Graphics Engine
- **3D Rendering**: Custom Win32 GDI-based 3D engine
- **Projection**: Perspective projection with proper depth sorting
- **Animation**: Smooth 90° rotations at 10°/frame
- **Lighting**: Dynamic face shading based on normals
- **Culling**: Backface culling for performance

### Performance
- **Frame Rate**: 60 FPS (16ms frame time)
- **Move Queue**: Supports rapid key presses
- **Double Buffering**: Flicker-free rendering
- **Memory**: ~2MB RAM footprint

### Data Persistence
- **Format**: Plain text data file
- **Location**: `rubikscube_data.dat` (same directory as exe)
- **Auto-save**: On every significant event
- **Backup**: Manual backup recommended

---

## ?? Monetization System

### Earning Coins
- Solve cube: **10-50 coins** (based on moves)
  - < 150 moves: 10 coins
  - < 100 moves: 20 coins
  - < 75 moves: 30 coins
  - < 50 moves: 50 coins
- Complete achievements: **100-1000 coins**
- Daily challenge: **100+ coins**

### Spending Coins
- Unlock skins: **300-1000 coins**
- Future features: Power-ups, hints, tutorials

---

## ??? Roadmap

### Version 1.1 (Planned)
- [ ] Functional shop UI
- [ ] Achievements panel
- [ ] Leaderboard screen
- [ ] Sound effects
- [ ] Background music

### Version 1.2 (Future)
- [ ] Online leaderboards
- [ ] Multiplayer race mode
- [ ] Additional cube sizes (2x2, 4x4)
- [ ] Tutorial mode
- [ ] Statistics graphs

### Version 2.0 (Long-term)
- [ ] Mobile ports (iOS/Android)
- [ ] Web version (WebAssembly)
- [ ] VR support
- [ ] Custom skin editor

---

## ?? Contributing

Contributions are welcome! Here's how you can help:

1. **Fork** the repository
2. **Create** a feature branch (`git checkout -b feature/AmazingFeature`)
3. **Commit** your changes (`git commit -m 'Add AmazingFeature'`)
4. **Push** to the branch (`git push origin feature/AmazingFeature`)
5. **Open** a Pull Request

### Contribution Ideas
- Add new skins
- Implement solving algorithms
- Improve UI/UX
- Add sound effects
- Optimize rendering
- Fix bugs
- Write documentation

---

## ?? License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## ?? Acknowledgments

- **Rubik's Cube** concept by Ern? Rubik
- **Win32 API** by Microsoft
- **C++ Standard Library**
- All contributors and players

---

## ?? Contact

**Lucas** - Project Creator

- GitHub: [@YourGitHubUsername](https://github.com/YourGitHubUsername)
- Email: your.email@example.com

**Project Link**: [https://github.com/YourGitHubUsername/RubikCubeLucas](https://github.com/YourGitHubUsername/RubikCubeLucas)

---

## ?? Star History

[![Star History Chart](https://api.star-history.com/svg?repos=YourGitHubUsername/RubikCubeLucas&type=Date)](https://star-history.com/#YourGitHubUsername/RubikCubeLucas&Date)

---

<div align="center">

**Made with ?? by Lucas**

If you enjoy this game, please consider giving it a ?!

[Report Bug](../../issues) • [Request Feature](../../issues) • [Discussions](../../discussions)

</div>
