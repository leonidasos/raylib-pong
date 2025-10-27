//
// Created by leoni on 22.10.2025.
//

#include "core/window.h"

#include <iostream>

#include "raylib.h"
#include "game/game.h"

namespace Core
{
    Window::Window()
    {
        std::cout << "Creating window.\n";
    }

    Window::~Window()
    {
        std::cout << "Destructor ~Window().\n";
    }

    void Window::GameToggleFullScreenWindow(int width, int height)
    {
        if (IsWindowMaximized())
        {
            const int monitor = GetCurrentMonitor();
            SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
            TraceLog(LOG_INFO, "Window full screen");
            ToggleFullscreen();
        } else
        {
            ToggleFullscreen();
            SetWindowSize(width, height);
        }
    }

    void Window::CheckFullScreenMode()
    {
        if (IsWindowMaximized() && !GetGameFullScreenMode())
        {
            SetFullScreenMode(true);
            GameToggleFullScreenWindow(GetScreenWidth(), GetScreenHeight());
        } else if (IsWindowMaximized() && GetGameFullScreenMode())
        {
            SetFullScreenMode(false);
            GameToggleFullScreenWindow(GetScreenWidth(), GetScreenHeight());
        }
    }

    void Window::Init()
    {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        InitWindow(Game::GameConfig::INIT_SCREEN_WIDTH, Game::GameConfig::INIT_SCREEN_HEIGHT, Game::GameConfig::WINDOW_TITLE);
        SetTargetFPS(60);
        SetWindowSize(Game::GameConfig::INIT_SCREEN_WIDTH, Game::GameConfig::INIT_SCREEN_HEIGHT);
    }

    void Window::UpdateScaleFactor(int initScreenWidth, int initScreenHeight, float& scaleFactor)
    {
        const int currentMonitor = GetCurrentMonitor();
        const float scaleFactorX =
                static_cast<float>(GetScreenWidth()) / static_cast<float>(initScreenWidth);
        const float scaleFactorY =
                static_cast<float>(GetScreenHeight()) / static_cast<float>(initScreenHeight);

        TraceLog(LOG_INFO, "Monitor name: %s, width: %d, height: %d", GetMonitorName(currentMonitor),
                 GetMonitorWidth(currentMonitor), GetMonitorWidth(currentMonitor));
        TraceLog(LOG_INFO, "Screen game window, width: %d, height: %d", GetScreenWidth(), GetScreenHeight());

        scaleFactor  = (scaleFactorX + scaleFactorY) / 2.0f;
        TraceLog(LOG_INFO, "Scale factor: %f\n", scaleFactor);
    }
}
