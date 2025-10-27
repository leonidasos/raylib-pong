//
// Created by leoni on 21.10.2025.
//

#ifndef THE_GAMING_PADDLE_H
#define THE_GAMING_PADDLE_H
#include "game.h"
#include "raylib.h"

namespace Game
{
    class Paddle
    {
    public:
        Paddle() = default;

        Paddle(const Paddle &other)
        {
        }

        Paddle(Paddle &&other) noexcept
        {
        }

        virtual ~Paddle();

        void Draw() const;

        virtual void SetPosition(const float x, const float y);

        virtual void InitRectangle();

        virtual void InitPaddle();

        virtual void Move();

        void SetWidth(float width)
        {
            m_rectangle.width = width * GameConfig::SCALE_FACTOR;
        }

        void SetHeight(float height)
        {
            m_rectangle.height = height * GameConfig::SCALE_FACTOR;
        }

        float GetWidth() const
        {
            return m_rectangle.width * GameConfig::SCALE_FACTOR;
        }

        float GetHeight() const
        {
            return m_rectangle.height * GameConfig::SCALE_FACTOR;
        }

        Rectangle GetRectangle()
        {
            return m_rectangle;
        }

        float GetOffsetXPosition() const
        {
            return m_offsetXPosition * GameConfig::SCALE_FACTOR;
        }

        void SetSpeed(float speed)
        {
            m_speed = speed * GameConfig::SCALE_FACTOR;
        }

        float GetSpeed() const
        {
            return m_speed * GameConfig::SCALE_FACTOR;
        }

        float currentPositionX{0};
        float currentPositionY{0};

        float lastPositionY{0.f};
        float m_targetSpeed{0.f};
        float m_currentSpeed{0.f};

    private:
        Rectangle m_rectangle;
        float m_speed{950.0};
        float m_width{25.0};
        float m_height{120.0};
        float m_offsetXPosition{10.0f};
    };
}
#endif //THE_GAMING_PADDLE_H
