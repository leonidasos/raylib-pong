// Created by leoni on 21.10.2025.
//
#include "game/game.h"

#include <iostream>

#include "game/ball.h"
#include "game/paddle.h"
#include "game/paddle_ai.h"
#include "core/window.h"

namespace Game
{
    GamePong::GamePong() = default;

    float GameConfig::SCALE_FACTOR = 1;

    GamePong::~GamePong()
    {
        std::cout << "Destructor GamePong::~GamePong.\n";
    }

    void GamePong::CreateGame()
    {
        window = std::make_unique<Core::Window>();
        window->Init();
        window->UpdateScaleFactor(GameConfig::INIT_SCREEN_WIDTH, GameConfig::INIT_SCREEN_HEIGHT,
                                  Game::GameConfig::SCALE_FACTOR);

        TraceLog(LOG_INFO, "Starting the game.\n");

        ball = std::make_unique<Game::Ball>(Game::GameConfig::INIT_SCREEN_WIDTH / 2.0f,
                                            Game::GameConfig::INIT_SCREEN_HEIGHT / 2.0f,
                                            15.f);

        paddle = std::make_unique<Game::Paddle>();
        paddle->InitPaddle();

        ai_paddle = std::make_unique<Game::AIPaddle>();
        ai_paddle->InitPaddle();
        texture = LoadTexture(ASSETS_PATH"cup.png");
        texture.width *= 0.1;
        texture.height *= 0.1;
    }

    void GamePong::Update()
    {
        if (IsWindowResized())
        {
            window->UpdateScaleFactor(GameConfig::INIT_SCREEN_WIDTH, GameConfig::INIT_SCREEN_HEIGHT,
                                      Game::GameConfig::SCALE_FACTOR);
            window->CheckFullScreenMode();

            TraceLog(LOG_INFO, "Window resized.\n");

            return;
        }

        if (HasWinnerInGame())
        {
            return;
        }

        ball->Move();
        paddle->Move();
        ai_paddle->Move(ball->positionY);

        // hit AI
        if ((ball->positionX + ball->GetRadius()) >= GetScreenWidth() - paddle->GetOffsetXPosition())
        {
            m_p1Points++;
            ball->Restart(false);
            TraceLog(LOG_INFO, "Collision detected on AI side.");
            return;
        }

        //hit player
        if ((ball->positionX - ball->GetRadius()) <= paddle->GetOffsetXPosition())
        {
            m_p2Points++;
            ball->Restart(true);
            TraceLog(LOG_INFO, "Collision detected on PLAYER side.");
            return;
        }

        TestPaddleCollision(paddle.get());

        //DEBUG
        // DrawRectangle(GetScreenWidth() - ai_paddle->GetWidth(), 35, ai_paddle->GetWidth(), ai_paddle->GetHeight(), RED);
        TestPaddleCollision(ai_paddle.get());
    }

    void GamePong::Draw()
    {
        if (m_winner == WINER::NONE)
        {
            // DrawLine(Config::INIT_SCREEN_WIDTH / 2, 0, Config::INIT_SCREEN_WIDTH / 2, Config::INIT_SCREEN_HEIGHT, WHITE);
            DrawLine(GetScreenWidth() / 2, 0, GetScreenWidth() / 2, GetScreenHeight(), WHITE);
            ball->Draw();
            paddle->Draw();
            ai_paddle->Draw();
            DrawScoreOnTable(m_p1Points, m_p2Points);
        } else
        {
            DrawFinalScore();
        }
    }

    void GamePong::DrawWinGame()
    {
        const int texture_x = GetScreenWidth() / 2 - texture.width / 2;
        const int texture_y = (GetScreenHeight() + 100) / 2 - texture.height / 2;
        DrawTexture(texture, texture_x, texture_y, WHITE);
    }

    void GamePong::TestPaddleCollision(Paddle *testPaddle)
    {
        if (CheckCollisionCircleRec(Vector2(ball->positionX, ball->positionY), ball->GetRadius(),
                                    testPaddle->GetRectangle()))
        {
            ball->ReverseDirection();
            ball->Accelerate();
        }
    }

    void GamePong::DrawFinalScore()
    {
        DrawScoreOnTable(m_p1Points, m_p2Points);
        DrawWinner();
        DrawWinGame();
    }

    void GamePong::DrawScoreOnTable(const int &playerOnePoints, const int &playerTwoPoints)
    {
        const auto [x, y] = MeasureTextEx(GetFontDefault(), TextFormat("%d", playerOnePoints), 32, 1);
        DrawText(TextFormat("%d", playerOnePoints), (GetScreenWidth() / 2) - 30 - x, y + 5, 32, WHITE);
        DrawText(TextFormat("%d", playerTwoPoints), (GetScreenWidth() / 2) + 30, y + 5, 32, WHITE);
    }

    void GamePong::DrawWinner()
    {
        const char *player = nullptr;
        switch (m_winner)
        {
            case WINER::PLAYER:
                player = GameConfig::HUMAN_WINS;
                break;
            case WINER::COMPUTER:
                player = GameConfig::COMPUTER_WINS;
                break;
            default:
                return;
        }

        const auto [x, y] = MeasureTextEx(GetFontDefault(), player, 32, 1);
        DrawTextEx(GetFontDefault(), player,
                   Vector2(GetScreenWidth() / 2 - x / 2, GetScreenHeight() / 2 - y), 40.f,
                   1.0f, GREEN);
    }

    bool GamePong::HasWinnerInGame()
    {
        if (m_p1Points >= Game::GameConfig::MAX_SCORE_TO_WIN)
        {
            m_winner = WINER::PLAYER;
            return true;
        } else if (m_p2Points >= Game::GameConfig::MAX_SCORE_TO_WIN)
        {
            m_winner = WINER::COMPUTER;
            return true;
        }
        return false;
    }
}
