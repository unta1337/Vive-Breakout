#include "player.h"

void PlayerInit(Player *player, double screenWidth, double screenHeight)
{
    player->size = (Vector2){ 100.0f, 20.0f };
    player->position = (Vector2){ 
        (float)((screenWidth - player->size.x) / 2.0), 
        (float)(screenHeight - player->size.y - 50.0) 
    };
    player->speed = 1280.0;
    player->color = WHITE;
}

void PlayerUpdate(Player *player, double screenWidth, double deltaTime)
{
    // Handle keyboard input (direct key checks)
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        player->position.x -= (float)(player->speed * deltaTime);
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        player->position.x += (float)(player->speed * deltaTime);
    }

    // Bound the paddle within the screen edges
    if (player->position.x < 0.0f) {
        player->position.x = 0.0f;
    }
    if (player->position.x > screenWidth - player->size.x) {
        player->position.x = screenWidth - player->size.x;
    }
}

void PlayerDraw(const Player *player)
{
    // Draw the paddle as a rounded rectangle for a cleaner look
    Rectangle rec = { player->position.x, player->position.y, player->size.x, player->size.y };
    DrawRectangleRec(rec, player->color);
}
