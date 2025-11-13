# ?? Guide to Upload RubikCubeLucas to GitHub

This guide will help you upload the project to GitHub step by step.

## ?? Prerequisites

1. **GitHub Account**: If you don't have one, create it at [github.com](https://github.com)
2. **Git installed**: Download from [git-scm.com](https://git-scm.com/)

## ?? Steps to Upload the Project

### 1. Initialize Local Repository

Open PowerShell or CMD in the project folder and run:

```bash
# Initialize Git
git init

# Configure your user (replace with your data)
git config user.name "Your Name"
git config user.email "your.email@example.com"
```

### 2. Add Files to Repository

```bash
# Add all files (the .gitignore will exclude unnecessary ones)
git add .

# Verify what files will be added
git status

# Make the first commit
git commit -m "Initial commit: RubikCubeLucas v1.0.0"
```

### 3. Create Repository on GitHub

1. Go to [github.com](https://github.com) and sign in
2. Click the **"+"** button (top right) ? **"New repository"**
3. Configure the repository:
   - **Repository name**: `RubikCubeLucas`
   - **Description**: "A fully interactive 3D Rubik's Cube game with animations and monetization"
   - **Public** or **Private** (as you prefer)
   - **DO NOT** check "Initialize with README" (you already have one)
4. Click **"Create repository"**

### 4. Connect and Upload to Remote Repository

GitHub will show you commands. Use these (replace USERNAME with your username):

```bash
# Add the remote repository
git remote add origin https://github.com/USERNAME/RubikCubeLucas.git

# Verify the connection
git remote -v

# Upload the code (first time)
git branch -M main
git push -u origin main
```

### 5. (Optional) Configure GitHub Pages

If you want a web page for the project:

1. Go to your repository on GitHub
2. Settings ? Pages
3. Source: Deploy from a branch
4. Branch: main ? /docs (if you have documentation) or /root
5. Save

## ?? Future Updates

To update the repository after making changes:

```bash
# See modified files
git status

# Add changes
git add .

# Commit with descriptive message
git commit -m "Description of changes"

# Upload to GitHub
git push
```

## ??? Create a Release (Version)

To create a downloadable version:

1. Go to your repository on GitHub
2. Click **"Releases"** ? **"Create a new release"**
3. Configure:
   - **Tag version**: v1.0.0
   - **Release title**: RubikCubeLucas v1.0.0
   - **Description**: Feature list (use CHANGELOG.md)
4. **Attach binaries**: Upload `RubikCubeLucas.exe`
5. Click **"Publish release"**

## ?? Useful Git Commands

```bash
# See commit history
git log --oneline

# See differences
git diff

# Create a new branch
git checkout -b feature/new-feature

# Switch branches
git checkout main

# Merge a branch
git merge feature/new-feature

# Discard changes
git checkout -- file.cpp

# See branches
git branch -a
```

## ?? Recommended Structure for GitHub

```
RubikCubeLucas/
??? .github/
?   ??? workflows/          # GitHub Actions (CI/CD)
??? src/                    # Source files (optional)
?   ??? *.cpp
?   ??? *.h
??? docs/                   # Additional documentation
??? assets/                 # Images, icons
??? .gitignore             # ? Already created
??? LICENSE                # ? Already created
??? README.md              # ? Already updated
??? CONTRIBUTING.md        # ? Already created
??? CHANGELOG.md           # ? Already created
??? build_full_game.bat    # ? Already exists
```

## ?? Improve README with Images

1. **Capture screenshots** of the game
2. Upload them to `assets/screenshots/` or use [imgur.com](https://imgur.com)
3. Add them to README:

```markdown
## Screenshots

![Gameplay](assets/screenshots/gameplay.png)
![Menu](assets/screenshots/menu.png)
```

## ??? Add Topics to Repository

On GitHub, go to your repository:
1. Click the ?? next to "About"
2. Add topics:
   - `rubiks-cube`
   - `cpp`
   - `game`
   - `3d`
   - `windows`
   - `opengl` (if applicable)

## ?? GitHub Actions (CI/CD) - Advanced

Create `.github/workflows/build.yml`:

```yaml
name: Build RubikCubeLucas

on: [push, pull_request]

jobs:
  build:
    runs-on: windows-latest
    steps:
    - uses: actions/checkout@v2
    - name: Build
      run: build_full_game.bat
```

## ? Final Checklist

Before uploading, verify:

- [ ] `.gitignore` is configured
- [ ] `README.md` is updated
- [ ] `LICENSE` is included
- [ ] No `.exe` files in repository
- [ ] No sensitive data (passwords, etc.)
- [ ] Code compiles without errors
- [ ] Comments are in English (optional)

## ?? Troubleshooting

### Error: "remote origin already exists"
```bash
git remote remove origin
git remote add origin https://github.com/USERNAME/RubikCubeLucas.git
```

### Error: "Authentication failed"
- Use a [Personal Access Token](https://github.com/settings/tokens)
- Instead of password, use the token

### Very large files
```bash
# See file sizes
git ls-files -s | sort -k4 -n -r | head -10

# Remove file from history
git filter-branch --force --index-filter \
  'git rm --cached --ignore-unmatch large_file.exe' \
  --prune-empty --tag-name-filter cat -- --all
```

## ?? Additional Help

- **Git Documentation**: [git-scm.com/doc](https://git-scm.com/doc)
- **GitHub Guides**: [guides.github.com](https://guides.github.com)
- **Markdown Guide**: [markdownguide.org](https://www.markdownguide.org)

---

## ?? Ready!

Your RubikCubeLucas project is now on GitHub and ready to share with the world.

**Project URL**: `https://github.com/USERNAME/RubikCubeLucas`

Don't forget to share the link! ??
