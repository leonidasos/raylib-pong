//
// Created by leoni on 21.10.2025.
//
#pragma once
#include <cstdint>

#include "game.h"

namespace Game
{
    class Ball
    {
    public:
        Ball(const float positionX, const float positionY, const float radius) : positionX(positionX),
            positionY(positionY), m_radius(radius)
        {
        }

        ~Ball()
        {
        };

        void Draw();

        bool IsOutsidePlayfield(const float position, const float windowSize) const;

        void Move();

        void Accelerate();

        void Decelerate();

        void ReverseDirection();

        void Restart(bool playerStarts);

        float GetRadius() const { return m_radius * GameConfig::SCALE_FACTOR; }
    public:
        float positionX{0};
        float positionY{0};
        float maxSqrAccelerateDistance = {500};
        float baseAccelerate{80};
        float speed{800.f};
        int8_t directionX{1};
        int8_t directionY{1};

    private:
        float m_radius{0};
        bool startAccelerate = false;
        Vector2 accelerateStartPosition{0, 0,};
    };
}
