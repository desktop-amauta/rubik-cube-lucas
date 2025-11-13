# ?? GITHUB UPLOAD COMMANDS - RubikCubeLucas

## ? Project Clean and Ready

The project has been successfully cleaned:
- ? All .exe files removed
- ? Temporary files removed
- ? Compilation files removed
- ? Complete documentation created

---

## ?? STEP BY STEP - COPY AND PASTE

### 1?? Initialize Git (in PowerShell or CMD)

```bash
cd "C:\Users\Lino\source\repos\Project1"

# Initialize repository
git init

# Configure your identity (change with your data)
git config user.name "Lucas"
git config user.email "your.email@example.com"
```

### 2?? Add Files

```bash
# Add all files
git add .

# See what files will be added
git status
```

**You should see**:
- ? .cpp and .h files
- ? .md files (documentation)
- ? .gitignore
- ? LICENSE
- ? .bat scripts
- ? You should NOT see .exe or .obj files

### 3?? First Commit

```bash
git commit -m "Initial commit: RubikCubeLucas v1.0.0

Features:
- Complete 3D Rubik's Cube game with smooth animations
- Monetization system with dual currency
- 6 unlockable skins with custom colors
- Achievement system with 6 achievements
- Local leaderboard (top 100)
- Daily challenge system
- Auto-save functionality
- Real-time timer and move counter
- Comprehensive documentation"
```

### 4?? Create Repository on GitHub

**Option A - From the Web**:
1. Go to: https://github.com/new
2. Repository name: `RubikCubeLucas`
3. Description: `A fully interactive 3D Rubik's Cube game with animations, skins, and achievements`
4. ? Public (or Private if you prefer)
5. ? DO NOT check "Add README" (you already have one)
6. ? DO NOT check ".gitignore" (you already have one)
7. ? DO NOT check "Choose a license" (you already have one)
8. Click: **Create repository**

**Option B - From CLI (if you have GitHub CLI)**:
```bash
gh repo create RubikCubeLucas --public --source=. --remote=origin
```

### 5?? Connect with GitHub

```bash
# Replace YOUR_USERNAME with your GitHub username
git remote add origin https://github.com/YOUR_USERNAME/RubikCubeLucas.git

# Verify the connection
git remote -v
```

### 6?? Upload the Code

```bash
# Rename branch to main (if necessary)
git branch -M main

# Push everything to GitHub
git push -u origin main
```

**If authentication is required**:
- Username: Your GitHub username
- Password: Use a **Personal Access Token** (not your password)
  - Generate token: https://github.com/settings/tokens

---

## ?? DONE! Your project is on GitHub

Access your repository at:
```
https://github.com/YOUR_USERNAME/RubikCubeLucas
```

---

## ?? ADDITIONAL STEP: Create Release v1.0.0

### 1. Recompile the Final Executable

```bash
# Recompile the game
build_full_game.bat
```

### 2. Create Release on GitHub

1. Go to your repository on GitHub
2. Click on **"Releases"** (right side)
3. Click on **"Create a new release"**
4. Configure:
   - **Tag version**: `v1.0.0`
   - **Release title**: `RubikCubeLucas v1.0.0 - Initial Release`
   - **Description**:
   
```markdown
# ?? RubikCubeLucas v1.0.0

First official release of RubikCubeLucas 3D Game!

## ? Features

- ?? Complete 3D Rubik's Cube with official colors
- ?? Smooth 90° face rotation animations
- ?? Real-time timer and move counter
- ?? Dual currency monetization system
- ?? 6 unlockable skins
- ?? 6 achievements with rewards
- ?? Local leaderboard (top 100)
- ?? Daily challenge system
- ?? Auto-save functionality

## ?? Installation

1. Download `RubikCubeLucas.exe` below
2. Run the executable
3. Start solving!

## ?? Controls

- **U/D/L/R/F/B** - Rotate faces
- **Shift + Key** - Counter-clockwise rotation
- **Mouse Drag** - Rotate 3D view

## ?? Changelog

Full changelog available in [CHANGELOG.md](CHANGELOG.md)

---

**Windows Only** | **~2MB** | **C++14**
```

5. **Attach binary**: Upload `RubikCubeLucas.exe`
6. Click **"Publish release"**

---

## ?? FUTURE UPDATES

When you make changes in the future:

```bash
# See what files changed
git status

# Add changes
git add .

# Commit with descriptive message
git commit -m "Brief description of the change

Additional details if necessary"

# Push to GitHub
git push
```

---

## ?? OPTIONAL IMPROVEMENTS

### Add Screenshots

1. Capture game screenshots
2. Create folder: `mkdir assets\screenshots`
3. Save images there
4. Update README.md:

```markdown
## Screenshots

![Gameplay](assets/screenshots/gameplay.png)
![Stats Panel](assets/screenshots/stats.png)
```

5. Upload:
```bash
git add assets/
git commit -m "Add game screenshots"
git push
```

### Add Badges to README

Edit README.md and add at the beginning:

```markdown
[![GitHub release](https://img.shields.io/github/v/release/YOUR_USERNAME/RubikCubeLucas)](https://github.com/YOUR_USERNAME/RubikCubeLucas/releases)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![C++](https://img.shields.io/badge/C++-14-blue.svg)](https://en.cppreference.com/w/cpp/14)
[![Platform](https://img.shields.io/badge/Platform-Windows-blue.svg)](https://www.microsoft.com/windows)
```

### Configure GitHub Topics

In your GitHub repository:
1. Click on ?? next to "About"
2. Add topics: `rubiks-cube`, `cpp`, `game`, `3d-graphics`, `windows`, `puzzle-game`
3. Save

---

## ? TROUBLESHOOTING

### Error: "remote origin already exists"
```bash
git remote remove origin
git remote add origin https://github.com/YOUR_USERNAME/RubikCubeLucas.git
```

### Error: "Authentication failed"
Use a Personal Access Token instead of password:
1. Go to: https://github.com/settings/tokens
2. Generate new token (classic)
3. Select: `repo` (all permissions)
4. Generate and copy the token
5. Use it as password when pushing

### File too large (>100MB)
GitHub doesn't accept files >100MB. Make sure:
- Don't upload .exe (they're in .gitignore)
- Don't upload large data (also in .gitignore)

### Change repository name
On GitHub ? Settings ? Rename
Then update remote:
```bash
git remote set-url origin https://github.com/YOUR_USERNAME/NEW_NAME.git
```

---

## ?? HELP

- **Git**: https://git-scm.com/doc
- **GitHub**: https://docs.github.com
- **Markdown**: https://www.markdownguide.org

---

## ? FINAL CHECKLIST

Before marking as complete, verify:

- [ ] Git initialized (`git init`)
- [ ] First commit done
- [ ] Repository created on GitHub
- [ ] Remote origin configured
- [ ] Code successfully uploaded (`git push`)
- [ ] README.md visible on GitHub
- [ ] LICENSE visible
- [ ] Release v1.0.0 created (optional but recommended)
- [ ] Topics configured
- [ ] Repository description added

---

## ?? CONGRATULATIONS!

Your RubikCubeLucas project is officially on GitHub and ready to:

? Be discovered by other developers
?? Receive contributions
?? Serve as portfolio
?? Evolve with new features
?? Get stars!

**Project link**: `https://github.com/YOUR_USERNAME/RubikCubeLucas`

Share the link and enjoy your open source project! ????

---

*Generated on: November 13, 2024*
*Version: 1.0.0**
