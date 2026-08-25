#include <windows.h>
#include <iostream>
#include "../lvgl/lvgl.h"
#include "../lvgl/include/lvgl/drivers/windows/lv_windows_display.h"
#include "../lvgl/include/lvgl/drivers/windows/lv_windows_input.h"
#include "controllers/AppController.hpp"

static WNDPROC g_originalWndProc = NULL;

static LRESULT CALLBACK XeonCalcWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_CHAR) {
        wchar_t ch = (wchar_t)wParam;
        bool isCtrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        bool isShift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        
        // Pass printable chars and basic control keys
        if (ch >= 32 || ch == '\r' || ch == '\n' || ch == 8 || ch == 27) {
            AppController::getInstance().handleKeyPress((uint32_t)ch, isCtrl, isShift);
        }
    } else if (uMsg == WM_KEYDOWN) {
        bool isCtrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        bool isShift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

        if (wParam == VK_RETURN) {
            AppController::getInstance().handleKeyPress('=', isCtrl, isShift);
        } else if (wParam == VK_BACK || wParam == VK_DELETE) {
            AppController::getInstance().handleKeyPress(8, isCtrl, isShift);
        } else if (wParam == VK_ESCAPE) {
            AppController::getInstance().handleKeyPress(27, isCtrl, isShift);
        } else if (isCtrl && (wParam == 'H' || wParam == 'M' || (wParam >= '1' && wParam <= '7'))) {
            AppController::getInstance().handleKeyPress((uint32_t)wParam, true, isShift);
        }
    }

    if (g_originalWndProc) {
        return CallWindowProcW(g_originalWndProc, hwnd, uMsg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 1. Initialize LVGL Core
    lv_init();

    // 2. Create Native Windows Display Window (Fluent & Resizable)
    int32_t initialWidth = 460;
    int32_t initialHeight = 680;
    int32_t zoomLevel = 100;
    bool allowDpiOverride = false;
    bool simulatorMode = false; // Application Mode (allows dynamic window resizing)

    lv_display_t* display = lv_windows_create_display(
        L"XeonCalc Professional",
        initialWidth,
        initialHeight,
        zoomLevel,
        allowDpiOverride,
        simulatorMode
    );

    if (!display) {
        MessageBoxW(NULL, L"Gagal menginisialisasi display window LVGL.", L"XeonCalc Error", MB_ICONERROR);
        return 1;
    }

    // 3. Acquire Mouse/Touch & Keyboard Input Devices
    lv_windows_acquire_pointer_indev(display);
    lv_windows_acquire_keypad_indev(display);

    // 4. Hook Window Handle for Icon & Direct Keyboard Support
    HWND hwnd = lv_windows_get_display_window_handle(display);
    if (hwnd) {
        HICON hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));
        if (hIcon) {
            SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
            SendMessage(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)hIcon);
        }

        // Subclass Window Proc for full PC keyboard event routing
        g_originalWndProc = (WNDPROC)SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)XeonCalcWndProc);
    }

    // 5. Initialize XeonCalc MVC Controller & GUI Views
    AppController::getInstance().init();

    // 6. Main High-Performance UI Event Loop
    while (true) {
        uint32_t sleepTime = lv_timer_handler();
        if (sleepTime == LV_NO_TIMER_READY) {
            sleepTime = LV_DEF_REFR_PERIOD;
        }
        if (sleepTime > 30) {
            sleepTime = 30;
        }
        Sleep(sleepTime);
    }

    return 0;
}

int main(int argc, char* argv[]) {
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOW);
}
