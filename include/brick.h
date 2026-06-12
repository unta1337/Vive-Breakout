#ifndef BRICK_H
#define BRICK_H

#include "raylib.h"
#include "raymath.h"
#include "ball.h"

#define BRICK_ROWS 6
#define BRICK_COLS 12

typedef struct {
    Rectangle rect;
    int health;
    int maxHealth;
    Color color;
} Brick;

// Initializes the brick grid with a creative, procedural/random layout
void BricksInit(Brick *bricks, int rows, int cols, double screenWidth);

// Checks and handles collisions between the ball and all active bricks
void BricksCollideWithBall(Brick *bricks, int count, Ball *ball);

// Draws all active bricks
void BricksDraw(const Brick *bricks, int count);

#endif // BRICK_H
