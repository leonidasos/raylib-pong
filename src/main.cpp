#include "raylib.h"
#include <iostream>

#include "core/window.h"
#include "game/game.h"

int main() {

    const std::unique_ptr<Game::GamePong> game = std::make_unique<Game::GamePong>();
    game->CreateGame();

    while (!WindowShouldClose()) {

        game->Update();

        BeginDrawing();
            ClearBackground(BLACK);
            game->Draw();
        EndDrawing();

        if (IsKeyDown(KEY_ESCAPE)) {
            break;
        }
    }
    
    std::cout << "End!" << "\n";
    CloseWindow();

    return 0;
}
