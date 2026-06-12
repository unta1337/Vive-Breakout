#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct {
    Vector2 position;
    Vector2 size;
    double speed;
    Color color;
} Player;

// Initializes the player paddle at the bottom-center of the screen
void PlayerInit(Player *player, double screenWidth, double screenHeight);

// Updates player position based on user input (Left/Right arrow keys or A/D keys)
void PlayerUpdate(Player *player, double screenWidth, double deltaTime);

// Draws the player paddle on the screen
void PlayerDraw(const Player *player);

#endif // PLAYER_H
