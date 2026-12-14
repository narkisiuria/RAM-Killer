#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <cstdio>
#include <string>
#include <random>
#include <thread>
#include <winternl.h>
#include <chrono>
#include <shlobj.h>
#include <urlmon.h>

void messagesFlood(std::string msg, int count);

int main() {
    std::thread myThread(messagesFlood, "RAM ERROR", 999999999999999);
    myThread.join(); 

    std::cout << "Press Enter to close all message boxes..." << std::endl;
    std::cin.get();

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

        std::thread boxThread([msg, uniqueTitle]() {
            MessageBoxA(NULL, msg.c_str(), uniqueTitle.c_str(), MB_OK);
        });

        boxThread.detach();

        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        HWND hwnd = FindWindowA(NULL, uniqueTitle.c_str());

        if (hwnd != NULL) {
            SetWindowPos(hwnd, NULL, randomX, randomY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_SHOWWINDOW);
        }
    }
}