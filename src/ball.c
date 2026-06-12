#include "ball.h"
#include <math.h>

void BallInit(Ball *ball, float screenWidth, float screenHeight)
{
    (void)screenWidth;
    (void)screenHeight;
    ball->position = (Vector2){ 0.0f, 0.0f };
    ball->velocity = (Vector2){ 0.0f, 0.0f };
    ball->radius = 8.0f;
    ball->color = (Color){ 0xff, 0xc0, 0x00, 0xff }; // Vibrant gold/yellow
    ball->active = false;
}

void BallLaunch(Ball *ball, const Player *player)
{
    ball->active = true;
    ball->position = (Vector2){
        player->position.x + player->size.x / 2.0f,
        player->position.y - ball->radius - 2.0f // Position slightly above paddle to avoid immediate collision
    };
    ball->velocity = (Vector2){ 0.0f, -720.0f }; // Shoot straight up (covers 720px height in 1s)
}

void BallUpdate(Ball *ball, float screenWidth, float screenHeight, float deltaTime)
{
    if (!ball->active) {
        return;
    }

    ball->position.x += ball->velocity.x * deltaTime;
    ball->position.y += ball->velocity.y * deltaTime;

    // Bounce off left and right walls (only bounce if moving towards the wall to prevent getting stuck)
    if ((ball->position.x - ball->radius <= 0.0f && ball->velocity.x < 0.0f) || 
        (ball->position.x + ball->radius >= screenWidth && ball->velocity.x > 0.0f)) {
        ball->velocity.x *= -1.0f;
    }

    // Bounce off the top wall (ceiling)
    if (ball->position.y - ball->radius <= 0.0f && ball->velocity.y < 0.0f) {
        ball->velocity.y *= -1.0f;
    }

    // Deactivate if it falls off the bottom of the screen
    if (ball->position.y - ball->radius > screenHeight) {
        ball->active = false;
    }
}

void BallCollideWithPaddle(Ball *ball, const Player *player)
{
    if (!ball->active) {
        return;
    }

    Rectangle paddleRec = { player->position.x, player->position.y, player->size.x, player->size.y };

    if (CheckCollisionCircleRec(ball->position, ball->radius, paddleRec)) {
        // Position the ball just above the paddle to prevent getting stuck
        ball->position.y = player->position.y - ball->radius;

        // Bouncing direction depends on where the ball hits the paddle (Hit Factor)
        // Range: -1.0 (far left edge) to 1.0 (far right edge)
        float paddleCenterX = player->position.x + player->size.x / 2.0f;
        float hitFactor = (ball->position.x - paddleCenterX) / (player->size.x / 2.0f);

        // Clamp hitFactor to prevent extremely shallow horizontal bounce angles
        if (hitFactor < -0.85f) hitFactor = -0.85f;
        if (hitFactor > 0.85f) hitFactor = 0.85f;

        // Preserve the magnitude (speed) of the ball's velocity
        float speed = sqrtf(ball->velocity.x * ball->velocity.x + ball->velocity.y * ball->velocity.y);
        
        // Calculate new velocity vector based on hit factor
        ball->velocity.x = speed * hitFactor;
        // Make sure it goes upwards (negative y)
        ball->velocity.y = -sqrtf(speed * speed - ball->velocity.x * ball->velocity.x);
    }
}

void BallDraw(const Ball *ball)
{
    if (!ball->active) {
        return;
    }
    DrawCircleV(ball->position, ball->radius, ball->color);
}
