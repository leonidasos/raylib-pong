//
// Created by leoni on 21.10.2025.
//

#include "game/paddle.h"

#include <algorithm>
#include <iostream>

#include "raylib.h"
#include "game/game.h"

namespace Game
{
    void Paddle::Move()
    {
        if (currentPositionY > 0 && (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)))
        {
            currentPositionY = currentPositionY - GetSpeed() * GetFrameTime();
        } else if (
            currentPositionY < GetScreenHeight() - GetHeight()
            && (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        )
        {
            currentPositionY = currentPositionY + GetSpeed() * GetFrameTime();
            // TraceLog(LOG_INFO, "Paddle y: %f", positionY);
        }

        currentPositionY = std::clamp(currentPositionY, 0.f, GetScreenHeight() - GetHeight());
        currentPositionX = GetOffsetXPosition();
        SetPosition(currentPositionX, currentPositionY);
    }

    Paddle::~Paddle()
    {
        std::cout <<  "Paddle::~Paddle\n";
    }

    void Paddle::Draw() const
    {
        DrawRectangle(currentPositionX, currentPositionY, GetWidth(), GetHeight(), WHITE);
    }

    void Paddle::SetPosition(const float x, const float y)
    {
        m_rectangle.x = x;
        m_rectangle.y = y;
    }

    void Paddle::InitRectangle()
    {
        m_rectangle = Rectangle(currentPositionX, currentPositionY, m_width, m_height);
    }

    void Paddle::InitPaddle()
    {
        currentPositionX = GetOffsetXPosition();
        currentPositionY = GameConfig::INIT_SCREEN_HEIGHT / 2.0 - 60;
        lastPositionY = currentPositionY;
        InitRectangle();
    }
}
