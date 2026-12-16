#include <iostream>
#include <windows.h>
#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <cstring>
#include <system_error>

#pragma comment(lib, "user32.lib")

void messagesFlood(std::string msg, int count);

BOOL CALLBACK closeBoxesProc(HWND hwnd, LPARAM lParam) {
    char title[256];
    GetWindowTextA(hwnd, title, sizeof(title));
    if (strncmp(title, "Error_", 6) == 0) {
        PostMessageA(hwnd, WM_CLOSE, 0, 0);
    }
    return TRUE;
}

int main() {
    const int COUNT = 9999999;

    std::thread myThread(messagesFlood, "RAM ERROR", COUNT);
    myThread.detach();

    std::cout << "Flooding with " << COUNT << " popups..." << std::endl;
    std::cout << "Press Enter to close all message boxes..." << std::endl;
    std::cin.get();

    EnumWindows(closeBoxesProc, 0);
    std::cout << "Closed all popups. Exiting." << std::endl;

    return 0;
}

void messagesFlood(std::string msg, int count) {
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distX(0, screenWidth);
    std::uniform_int_distribution<> distY(0, screenHeight);

    for (int i = 0; i < count; i++) {
        int randomX = distX(gen);
        int randomY = distY(gen);

        std::string uniqueTitle = "Error_" + std::to_string(i);

        std::thread boxThread;
        try {
            boxThread = std::thread([msg, uniqueTitle]() {
                MessageBoxA(NULL, msg.c_str(), uniqueTitle.c_str(), MB_OK);
            });
        } catch (const std::system_error&) {
            std::cout << "[!] Thread limit reached at " << i << " popups." << std::endl;
            break;
        }
        boxThread.detach();

        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        HWND hwnd = FindWindowA(NULL, uniqueTitle.c_str());
        if (hwnd != NULL) {
            SetWindowPos(hwnd, NULL, randomX, randomY, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
        }
    }
}
