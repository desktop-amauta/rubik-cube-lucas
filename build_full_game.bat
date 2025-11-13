@echo off
echo ========================================
echo Building RubikCubeLucas 3D Game
echo ========================================
echo.

REM Clean old files
if exist RubikCubeLucas.exe del RubikCubeLucas.exe
if exist *.obj del *.obj

echo Compiling...
cl /EHsc /std:c++14 /O2 ^
   WinMain.cpp ^
   RubiksCube.cpp ^
   RubiksCubeGUI.cpp ^
   GameData.cpp ^
   /link user32.lib gdi32.lib ^
   /SUBSYSTEM:WINDOWS ^
   /OUT:RubikCubeLucas.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo ========================================
    echo.
    echo Starting game...
    start RubikCubeLucas.exe
) else (
    echo.
    echo ========================================
    echo Build failed!
    echo ========================================
    pause
)
