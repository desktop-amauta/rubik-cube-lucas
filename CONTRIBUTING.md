# Contributing to RubikCubeLucas

First off, thank you for considering contributing to RubikCubeLucas! ??

## Code of Conduct

This project and everyone participating in it is governed by our Code of Conduct. By participating, you are expected to uphold this code.

## How Can I Contribute?

### Reporting Bugs ??

Before creating bug reports, please check the existing issues to avoid duplicates. When you create a bug report, include as many details as possible:

- **Use a clear and descriptive title**
- **Describe the exact steps to reproduce the problem**
- **Provide specific examples** to demonstrate the steps
- **Describe the behavior you observed** and what you expected
- **Include screenshots** if applicable
- **System information**: Windows version, RAM, etc.

### Suggesting Enhancements ?

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion:

- **Use a clear and descriptive title**
- **Provide a detailed description** of the suggested enhancement
- **Explain why this enhancement would be useful**
- **List some examples** of how it would work

### Pull Requests ??

1. **Fork the repo** and create your branch from `main`
2. **Follow the coding style** used in the project
3. **Test your changes** thoroughly
4. **Update documentation** if needed
5. **Write clear commit messages**

#### Coding Standards

- Use **C++14** standard
- Follow **camelCase** for variables and functions
- Follow **PascalCase** for classes
- Add **comments** for complex logic
- Keep functions **focused and small**
- Use **meaningful names** for variables

#### Example:
```cpp
// Good
void RubiksCube::rotateFaceClockwise(Face face) {
    // Rotate the specified face 90 degrees clockwise
    // ... implementation
}

// Bad
void RubiksCube::rot(int f) {
    // ... implementation
}
```

### Adding New Features

#### New Skins
To add a new skin, edit `GameData.cpp`:

```cpp
CubeSkin mySkin;
mySkin.id = "my_skin";
mySkin.name = "My Awesome Skin";
mySkin.description = "Description of my skin";
mySkin.price = 500;
mySkin.unlocked = false;
mySkin.colorWhite = RGB(255, 255, 255);
// ... set other colors
skins[mySkin.id] = mySkin;
```

#### New Achievements
Add achievements in `GameData::initializeAchievements()`:

```cpp
Achievement myAchievement;
myAchievement.id = "my_achievement";
myAchievement.name = "Achievement Name";
myAchievement.description = "What to do";
myAchievement.reward = 100;  // Coins
myAchievement.target = 1;     // Goal
achievements[myAchievement.id] = myAchievement;
```

### Testing

Before submitting a pull request:

1. **Compile the project** without errors
2. **Test all basic functionality**:
   - Cube rotations (all 6 faces)
   - Mouse camera rotation
   - Shuffle and Reset
   - Timer and move counter
3. **Test your specific changes**
4. **Check for memory leaks** (if applicable)

### Git Commit Messages

- Use the present tense ("Add feature" not "Added feature")
- Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
- Limit the first line to 72 characters or less
- Reference issues and pull requests liberally after the first line

#### Examples:
```
Add neon skin option to game data
Fix animation bug on back face rotation
Update README with new building instructions
Refactor cube rendering for better performance
```

## Project Structure

```
RubikCubeLucas/
??? WinMain.cpp          # Entry point, window management
??? RubiksCube.h/cpp     # Core cube logic and algorithms
??? RubiksCubeGUI.h/cpp  # 3D rendering, animations, UI
??? GameData.h/cpp       # Progression, skins, achievements
??? MenuScreen.h         # Menu system (in progress)
??? build_full_game.bat  # Build script
```

## Development Setup

### Prerequisites
- Visual Studio 2019+ with C++ Desktop Development
- Windows SDK
- Git

### Getting Started
```bash
# Clone your fork
git clone https://github.com/YOUR_USERNAME/RubikCubeLucas.git

# Create a branch
git checkout -b feature/my-new-feature

# Make your changes
# ...

# Build and test
build_full_game.bat

# Commit and push
git add .
git commit -m "Add my new feature"
git push origin feature/my-new-feature
```

## Questions?

Feel free to open an issue with your question or reach out to the maintainers.

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to RubikCubeLucas! ????
