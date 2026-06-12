#include "raylib.h"
#include "player.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Vive Breakout");
    SetTargetFPS(60);

    Color backgroundColor = { 0x18, 0x18, 0x18, 0xFF };

    Player player;
    PlayerInit(&player, SCREEN_WIDTH, SCREEN_HEIGHT);

    while (!WindowShouldClose() && !IsKeyPressed(KEY_Q)) {
        float deltaTime = GetFrameTime();

        // Update
        PlayerUpdate(&player, SCREEN_WIDTH, deltaTime);

        // Draw
        BeginDrawing();
        ClearBackground(backgroundColor);
        PlayerDraw(&player);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
