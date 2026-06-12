#include "raylib.h"
#include "player.h"
#include "ball.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Vive Breakout");
    SetTargetFPS(60);

    Color backgroundColor = { 0x18, 0x18, 0x18, 0xFF };

    Player player;
    PlayerInit(&player, SCREEN_WIDTH, SCREEN_HEIGHT);

    Ball ball;
    BallInit(&ball, SCREEN_WIDTH, SCREEN_HEIGHT);

    bool showTrajectory = false;

    while (!WindowShouldClose() && !IsKeyPressed(KEY_Q)) {
        float deltaTime = GetFrameTime();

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

        // Draw
        BeginDrawing();
        ClearBackground(backgroundColor);
        PlayerDraw(&player);
        
        if (showTrajectory) {
            BallDrawTrajectory(&ball, &player, SCREEN_WIDTH, SCREEN_HEIGHT);
        }
        
        BallDraw(&ball);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
