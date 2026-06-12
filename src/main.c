#include "raylib.h"
#include "player.h"
#include "ball.h"
#include "brick.h"
#include "utils.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Vive Breakout");
    SetTargetFPS(60);
    InitRand();

    Color backgroundColor = { 0x18, 0x18, 0x18, 0xFF };

    Player player;
    PlayerInit(&player, SCREEN_WIDTH, SCREEN_HEIGHT);

    Ball ball;
    BallInit(&ball, SCREEN_WIDTH, SCREEN_HEIGHT);

    Brick bricks[BRICK_ROWS * BRICK_COLS];
    BricksInit(bricks, BRICK_ROWS, BRICK_COLS, SCREEN_WIDTH);

    bool showTrajectory = false;

    while (!WindowShouldClose() && !IsKeyPressed(KEY_Q)) {
        double deltaTime = (double)GetFrameTime();

        // Update
        PlayerUpdate(&player, SCREEN_WIDTH, deltaTime);

        if (IsKeyPressed(KEY_SPACE) && !ball.active) {
            BallLaunch(&ball, &player);
        }

        if (IsKeyPressed(KEY_T)) {
            showTrajectory = !showTrajectory;
        }

        BallUpdate(&ball, SCREEN_WIDTH, SCREEN_HEIGHT, deltaTime);

        // Collisions
        BallCollideWithPaddle(&ball, &player);
        BricksCollideWithBall(bricks, BRICK_ROWS * BRICK_COLS, &ball);

        // Check if all bricks are cleared, then reset the level
        bool levelCleared = true;
        for (int i = 0; i < BRICK_ROWS * BRICK_COLS; ++i) {
            if (bricks[i].health > 0) {
                levelCleared = false;
                break;
            }
        }
        if (levelCleared) {
            BricksInit(bricks, BRICK_ROWS, BRICK_COLS, SCREEN_WIDTH);
            BallInit(&ball, SCREEN_WIDTH, SCREEN_HEIGHT);
        }

        // Draw
        BeginDrawing();
        ClearBackground(backgroundColor);
        
        BricksDraw(bricks, BRICK_ROWS * BRICK_COLS);
        PlayerDraw(&player);
        
        if (showTrajectory) {
            BallDrawTrajectory(&ball, &player, bricks, BRICK_ROWS * BRICK_COLS, SCREEN_WIDTH, SCREEN_HEIGHT);
        }
        
        BallDraw(&ball);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
