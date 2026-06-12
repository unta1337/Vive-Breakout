#ifndef BALL_H
#define BALL_H

#include "raylib.h"
#include "player.h"
#include <stdbool.h>

typedef struct {
    Vector2 position;
    Vector2 velocity;
    double radius;
    Color color;
    bool active;
} Ball;

// Initializes the ball as inactive
void BallInit(Ball *ball, double screenWidth, double screenHeight);

// Launces the ball from the center of the player paddle
void BallLaunch(Ball *ball, const Player *player);

// Updates the ball position and handles wall collisions
void BallUpdate(Ball *ball, double screenWidth, double screenHeight, double deltaTime);

// Checks and handles collision with the player paddle
void BallCollideWithPaddle(Ball *ball, const Player *player);

// Draws the predicted trajectory of the ball (including reflections off walls, paddle, and bricks)
void BallDrawTrajectory(const Ball *ball, const Player *player, const void *bricks, int brickCount, double screenWidth, double screenHeight);

// Draws the ball if it is active
void BallDraw(const Ball *ball);

#endif // BALL_H
