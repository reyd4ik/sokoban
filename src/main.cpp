#include <raylib.h>
#include <iostream>
#include <string>
#include "level.hpp"
#include "game.hpp"

const int TILE_SIZE = 64;

int main(int argc, char** argv) {
    std::string levelPath;
    if (argc > 1) {
        levelPath = argv[1];
    } else {
        #ifdef LEVELS_DIR
            levelPath = std::string(LEVELS_DIR) + "/level3.txt";
        #else
            levelPath = "levels/level3.txt";
        #endif
    }

    auto optLevel = LevelParser::fromFile(levelPath);
    if (!optLevel) {
        std::cerr << "Не удалось загрузить уровень: " << levelPath << std::endl;
        return 1;
    }

    Game game(std::move(*optLevel));
    const Level& level = game.level();

    int screenWidth = level.width * TILE_SIZE;
    int screenHeight = level.height * TILE_SIZE;
    
    InitWindow(screenWidth, screenHeight, "Sokoban C++");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))    game.tryMove(0, -1);
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))  game.tryMove(0, 1);
        if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))  game.tryMove(-1, 0);
        if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) game.tryMove(1, 0);
        if (IsKeyPressed(KEY_R)) game.reset();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (int y = 0; y < level.height; y++) {
            for (int x = 0; x < level.width; x++) {
                Rectangle rect = { (float)x * TILE_SIZE, (float)y * TILE_SIZE, (float)TILE_SIZE, (float)TILE_SIZE };
                char tile = level.tiles[y][x];
                if (tile == '#') {
                    DrawRectangleRec(rect, DARKGRAY);
                    DrawRectangleLinesEx(rect, 2, BLACK);
                } else {
                    DrawRectangleRec(rect, LIGHTGRAY);
                    if (tile == '.') {
                        DrawCircle(x * TILE_SIZE + TILE_SIZE / 2, y * TILE_SIZE + TILE_SIZE / 2, TILE_SIZE / 6, ORANGE);
                    }
                }
            }
        }

        for (auto [bx, by] : game.boxes()) {
            Rectangle rect = { (float)bx * TILE_SIZE + 4, (float)by * TILE_SIZE + 4, (float)TILE_SIZE - 8, (float)TILE_SIZE - 8 };
            bool onGoal = level.tiles[by][bx] == '.';
            DrawRectangleRec(rect, onGoal ? GREEN : BROWN);
            DrawRectangleLinesEx(rect, 2, BLACK);
        }

        int px = game.playerX() * TILE_SIZE + TILE_SIZE / 2;
        int py = game.playerY() * TILE_SIZE + TILE_SIZE / 2;
        DrawCircle(px, py, TILE_SIZE / 3, BLUE);

        if (game.isSolved()) {
            DrawText("YOU WIN!", screenWidth / 2 - MeasureText("YOU WIN!", 40) / 2, screenHeight / 2 - 20, 40, RED);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}