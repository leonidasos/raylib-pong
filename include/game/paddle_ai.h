//
// Created by leoni on 21.10.2025.
//

#pragma once

#include <chrono>

#include "game/paddle.h"

namespace Game
{
    class AIPaddle : public Paddle
    {
    public:
        AIPaddle() = default;

        ~AIPaddle() override;

        AIPaddle(const AIPaddle &other)
            : Paddle(other)
        {
        }

        explicit AIPaddle(const Paddle &other)
            : Paddle(other)
        {
        }

        AIPaddle(AIPaddle &&other) noexcept
            : Paddle(std::move(other))
        {
        }

        void TimerAlgorithm();

        void Move(const float &ballPositionY);

        void FollowAlgorithm(const float &ballPosition);

        bool isMovingUp{false};
        float speedDamping = 0.05f;
        std::chrono::time_point<std::chrono::steady_clock> start = std::chrono::steady_clock::now();
    };
}
