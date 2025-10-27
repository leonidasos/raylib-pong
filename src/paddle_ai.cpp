//
// Created by leoni on 21.10.2025.
//

#include "raylib.h"
#include "game/game.h"
#include "game/paddle_ai.h"
#include <chrono>
#include <cmath>
#include <iostream>

#include "raymath.h"


namespace Game
{
    AIPaddle::~AIPaddle()
    {
        // TraceLog(LOG_ALL, "AIPaddle::~AIPaddle");
        std::cout << "Destroying AIPaddle" << std::endl;
    }

    void AIPaddle::Move(const float &ballPositionY)
    {
        FollowAlgorithm(ballPositionY);
    }

    void AIPaddle::FollowAlgorithm(const float &ballPosition)
    {
        const auto now = std::chrono::steady_clock::now();
        const std::chrono::duration<double> delta = now - start;

        float minSpeed = GetSpeed() * 0.65;
        float maxSpeed = GetSpeed() * 3;

        if (delta.count() > 3.f)
        {
            int speedRandDelta = GetRandomValue(minSpeed, maxSpeed);

            m_targetSpeed = GetSpeed() + (std::rand() % 2 ? speedRandDelta : -speedRandDelta/2);

            start = now;
            TraceLog(LOG_INFO, "Target Speed AI: %f", m_targetSpeed);
        }

        m_targetSpeed = std::max(minSpeed, m_targetSpeed);
        m_currentSpeed = std::lerp(m_currentSpeed, m_targetSpeed, speedDamping);

        float targetY = ballPosition - (GetHeight()/ 2.0f);
        const float minY = 0.f;
        const float maxY = GetScreenHeight() - GetHeight();
        targetY = Clamp(targetY, 0.f, maxY);

        float maxDelta = m_currentSpeed * GetFrameTime();

        if (currentPositionY < targetY)
        {
            float displacement = targetY - currentPositionY;
            currentPositionY += std::min(displacement, maxDelta);
        } else if (currentPositionY > targetY)
        {
            float displacement = currentPositionY - targetY;
            currentPositionY -= std::min(displacement, maxDelta);
        }

        currentPositionY = Clamp(currentPositionY, minY, maxY);
        currentPositionX = GetScreenWidth() - (GetWidth() + GetOffsetXPosition());

        this->SetPosition(currentPositionX, currentPositionY);
    }
}
