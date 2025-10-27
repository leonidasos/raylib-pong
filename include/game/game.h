//
// Created by leoni on 21.10.2025.
//

#pragma once
#include <memory>

#include "raylib.h"

namespace Core
{
    class Window;
}

namespace Game
{
    class AIPaddle;
    class Paddle;
    class Ball;

    enum class WINER
    {
        NONE,
        PLAYER,
        COMPUTER
    };


    namespace GameConfig
    {
        extern float SCALE_FACTOR;

        constexpr int INIT_SCREEN_WIDTH(1980);
        constexpr int INIT_SCREEN_HEIGHT(1024);
        constexpr uint16_t MAX_SCORE_TO_WIN(3);
        constexpr Vector2 SCREEN_CENTER{INIT_SCREEN_WIDTH / 2.0f, INIT_SCREEN_HEIGHT / 2.0f};

        inline const char *WINDOW_TITLE{"Game ever game!"};
        inline const char *COMPUTER_WINS{"Computer wins!"};
        inline const char *HUMAN_WINS{"You are the winner!"};
    }

    class GamePong
    {
    public:
        GamePong();

        ~GamePong();

        static void UpdateScaleFactor();

        void CreateGame();

        void Update();

        void Draw();

        void DrawWinGame();

        void TestPaddleCollision(Paddle* testPaddle);

    private:
        void DrawFinalScore();

        void DrawScoreOnTable(const int &playerOnePoints, const int &playerTwoPoints);

        void DrawWinner();

        bool HasWinnerInGame();

        std::unique_ptr<Ball> ball;
        std::unique_ptr<Paddle> paddle;
        std::unique_ptr<AIPaddle> ai_paddle;
        std::unique_ptr<Core::Window> window;
        Texture2D texture;

    private:
        uint16_t m_p1Points{0};
        uint16_t m_p2Points{0};

        WINER m_winner{WINER::NONE};
    };
}
