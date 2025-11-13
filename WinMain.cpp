#include <windows.h>
#include "RubiksCube.h"
#include "RubiksCubeGUI.h"
#include "GameData.h"

// Global variables
RubiksCube* g_cube = nullptr;
RubiksCubeGUI* g_gui = nullptr;
GameData* g_gameData = nullptr;
HDC g_hdcMem = NULL;
HBITMAP g_hbmMem = NULL;
HBITMAP g_hbmOld = NULL;

// Forward declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void InitializeDoubleBuffering(HWND hwnd);
void CleanupDoubleBuffering();

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow) {
    
    // Register window class
    WNDCLASSEXA wc = {0};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "RubiksCubeClass";
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
    
    if (!RegisterClassExA(&wc)) {
        MessageBoxA(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }
    
    // Create window
    HWND hwnd = CreateWindowExA(
        0,
        "RubiksCubeClass",
        "RubikCubeLucas - 3D Game Edition",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1000, 750,
        NULL, NULL, hInstance, NULL);
    
    if (hwnd == NULL) {
        MessageBoxA(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }
    
    // Initialize game systems
    g_gameData = new GameData();
    g_cube = new RubiksCube();
    g_gui = new RubiksCubeGUI(hwnd, g_cube, g_gameData);
    
    // Start game session
    g_gameData->startSession();
    
    // Shuffle the cube to start
    g_cube->shuffle(20);
    
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    // Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    // Cleanup
    g_gameData->endSession();
    g_gameData->saveToFile();
    
    CleanupDoubleBuffering();
    delete g_gui;
    delete g_cube;
    delete g_gameData;
    
    return static_cast<int>(msg.wParam);
}

void InitializeDoubleBuffering(HWND hwnd) {
    RECT rect;
    GetClientRect(hwnd, &rect);
    
    HDC hdc = GetDC(hwnd);
    g_hdcMem = CreateCompatibleDC(hdc);
    g_hbmMem = CreateCompatibleBitmap(hdc, rect.right - rect.left, rect.bottom - rect.top);
    g_hbmOld = (HBITMAP)SelectObject(g_hdcMem, g_hbmMem);
    
    ReleaseDC(hwnd, hdc);
}

void CleanupDoubleBuffering() {
    if (g_hdcMem) {
        if (g_hbmOld) {
            SelectObject(g_hdcMem, g_hbmOld);
            DeleteObject(g_hbmMem);
        }
        DeleteDC(g_hdcMem);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            InitializeDoubleBuffering(hwnd);
            SetTimer(hwnd, 1, 16, NULL);  // ~60 FPS
            break;
            
        case WM_SIZE:
            if (g_gui) {
                RECT rect;
                GetClientRect(hwnd, &rect);
                g_gui->setWindowSize(rect.right - rect.left, rect.bottom - rect.top);
                
                // Recreate double buffer with new size
                CleanupDoubleBuffering();
                InitializeDoubleBuffering(hwnd);
            }
            break;
            
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            if (g_hdcMem && g_gui) {
                RECT rect;
                GetClientRect(hwnd, &rect);
                
                // Clear background
                HBRUSH bgBrush = CreateSolidBrush(RGB(240, 240, 240));
                FillRect(g_hdcMem, &rect, bgBrush);
                DeleteObject(bgBrush);
                
                // Draw to memory DC
                g_gui->onPaint(g_hdcMem);
                
                // Copy to screen
                BitBlt(hdc, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                       g_hdcMem, 0, 0, SRCCOPY);
            }
            
            EndPaint(hwnd, &ps);
            break;
        }
        
        case WM_LBUTTONDOWN:
            if (g_gui) {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                g_gui->onMouseDown(x, y);
            }
            break;
            
        case WM_LBUTTONUP:
            if (g_gui) {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                g_gui->onMouseUp(x, y);
            }
            break;
            
        case WM_MOUSEMOVE:
            if (g_gui) {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                g_gui->onMouseMove(x, y);
            }
            break;
            
        case WM_KEYDOWN:
            if (g_gui) {
                g_gui->onKeyPress(wParam);
            }
            break;
            
        case WM_TIMER:
            if (g_gui) {
                g_gui->onTimer();
            }
            break;
            
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}
