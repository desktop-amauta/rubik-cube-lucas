@echo off
echo ========================================
echo Cleaning RubikCubeLucas Project
echo ========================================
echo.

REM Delete all executable files
echo Deleting executable files...
del /Q *.exe 2>nul

REM Delete object files
echo Deleting object files...
del /Q *.obj 2>nul

REM Delete temporary files
echo Deleting temporary files...
del /Q *.tmp 2>nul
del /Q *.temp 2>nul
del /Q *.ilk 2>nul
del /Q *.pdb 2>nul

REM Delete game data files (optional - comment out if you want to keep)
REM echo Deleting game data files...
REM del /Q *.dat 2>nul

REM Delete Visual Studio files
echo Deleting Visual Studio files...
del /Q *.suo 2>nul
del /Q *.user 2>nul
del /Q *.sln 2>nul
del /Q *.vcxproj* 2>nul

REM Delete debug/release folders if they exist
if exist Debug rmdir /S /Q Debug
if exist Release rmdir /S /Q Release
if exist x64 rmdir /S /Q x64
if exist .vs rmdir /S /Q .vs

echo.
echo ========================================
echo Cleanup complete!
echo ========================================
echo.
echo The project is now ready for GitHub.
echo Next steps:
echo 1. Run: git init
echo 2. Run: git add .
echo 3. Run: git commit -m "Initial commit: RubikCubeLucas v1.0.0"
echo.
pause
