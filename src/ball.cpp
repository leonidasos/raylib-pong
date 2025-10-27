#include "game/ball.h"

#include "raymath.h"
#include "game/game.h"

namespace Game
{
    void Ball::Draw() { DrawCircle(positionX, positionY, m_radius * GameConfig::SCALE_FACTOR, WHITE); }

    bool Ball::IsOutsidePlayfield(const float position, const float windowSize) const
    {
        return position <= m_radius * GameConfig::SCALE_FACTOR || position >= (
                   windowSize - m_radius * GameConfig::SCALE_FACTOR);
    }

    void Ball::Move()
    {
        // Draw();

        // x not used
        // if (IsOutsidePlayfield(positionX, Config::INIT_SCREEN_WIDTH)) {
        // if (IsOutsidePlayfield(positionX, GetScreenWidth()))
        // {
        //     directionX *= -1;
        // }

        // y
        if (IsOutsidePlayfield(positionY, GetScreenHeight()))
        {
            directionY *= -1;
        }

        // TraceLog(LOG_INFO, "Ball::Move() %f called scale factor. \n", Config::SCALE_FACTOR);

        positionX += (speed * directionX * GameConfig::SCALE_FACTOR * GetFrameTime());
        positionY += (speed * directionY * GameConfig::SCALE_FACTOR * GetFrameTime());

        const float scaledMaxSqrAccelerateDistance = maxSqrAccelerateDistance * GameConfig::SCALE_FACTOR;
        if (startAccelerate && Vector2DistanceSqr(accelerateStartPosition, Vector2(positionX, positionY)) >= scaledMaxSqrAccelerateDistance * scaledMaxSqrAccelerateDistance)
        {
            Decelerate();
        }
    }

    void Ball::Accelerate()
    {
        if (!startAccelerate)
        {

            speed += (baseAccelerate * GameConfig::SCALE_FACTOR);
            accelerateStartPosition.x = positionX;
            accelerateStartPosition.y = positionY;
            startAccelerate = true;
            // TraceLog(LOG_INFO, "Accelerate start");
        }
    }

    void Ball::Decelerate()
    {
        if (startAccelerate)
        {
            startAccelerate = false;
            speed -= (baseAccelerate * GameConfig::SCALE_FACTOR);
            // TraceLog(LOG_INFO, "Ball::Decelerate");
        }
    }

    void Ball::ReverseDirection()
    {
        directionX *= -1;
    }

    void Ball::Restart(const bool playerStarts)
    {
        directionX = directionY = (playerStarts ? 1 : -1);
        positionX = GetScreenWidth() / 2;
        const int halfHeight = GetScreenHeight() / 2;

        positionY = GetRandomValue(-halfHeight / 2, halfHeight / 2) + halfHeight;

        if (startAccelerate)
        {
            Decelerate();
        }
    }
}
