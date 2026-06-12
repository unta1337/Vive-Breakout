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

void BallDrawTrajectory(const Ball *ball, const Player *player, float screenWidth, float screenHeight)
{
    if (!ball->active) {
        return;
    }

    Vector2 simPos = ball->position;
    Vector2 simVel = ball->velocity;
    float radius = ball->radius;
    
    int maxBounces = 3;
    float maxDist = 1500.0f;
    float distAccum = 0.0f;
    
    // Transparent version of the ball color (gold/yellow with 120 alpha)
    Color lineColor = (Color){ ball->color.r, ball->color.g, ball->color.b, 120 };

    for (int b = 0; b < maxBounces && distAccum < maxDist; ++b) {
        float tWallX = INFINITY;
        float nextVelX = simVel.x;
        
        if (simVel.x < 0.0f) {
            tWallX = (radius - simPos.x) / simVel.x;
            nextVelX = -simVel.x;
        } else if (simVel.x > 0.0f) {
            tWallX = (screenWidth - radius - simPos.x) / simVel.x;
            nextVelX = -simVel.x;
        }

        float tWallY = INFINITY;
        float nextVelY = simVel.y;
        
        if (simVel.y < 0.0f) {
            tWallY = (radius - simPos.y) / simVel.y;
            nextVelY = -simVel.y;
        } else if (simVel.y > 0.0f) {
            // Going down: Check if it hits the bottom screen edge (lost ball)
            tWallY = (screenHeight - radius - simPos.y) / simVel.y;
            
            // Check if it intersects the paddle plane y = player->position.y - radius
            float tPaddle = (player->position.y - radius - simPos.y) / simVel.y;
            if (tPaddle > 0.0f && tPaddle < tWallY) {
                float intersectX = simPos.x + simVel.x * tPaddle;
                // If the intersection is within the paddle bounds
                if (intersectX >= player->position.x && intersectX <= player->position.x + player->size.x) {
                    tWallY = tPaddle;
                    
                    // Predict paddle bounce dynamics (angle depends on hit position)
                    float paddleCenterX = player->position.x + player->size.x / 2.0f;
                    float hitFactor = (intersectX - paddleCenterX) / (player->size.x / 2.0f);
                    if (hitFactor < -0.85f) hitFactor = -0.85f;
                    if (hitFactor > 0.85f) hitFactor = 0.85f;
                    
                    float speed = sqrtf(simVel.x * simVel.x + simVel.y * simVel.y);
                    nextVelX = speed * hitFactor;
                    nextVelY = -sqrtf(speed * speed - nextVelX * nextVelX);
                }
            }
        }

        // Find the earliest collision time
        float t = fminf(tWallX, tWallY);
        if (t == INFINITY || t <= 0.0f) {
            break;
        }

        // Calculate distance for this segment
        float segmentDist = sqrtf(simVel.x * simVel.x + simVel.y * simVel.y) * t;
        
        // If it exceeds the maximum path limit, cap the segment and stop
        if (distAccum + segmentDist > maxDist) {
            float remainingDist = maxDist - distAccum;
            float tRemaining = remainingDist / sqrtf(simVel.x * simVel.x + simVel.y * simVel.y);
            Vector2 endPos = (Vector2){ simPos.x + simVel.x * tRemaining, simPos.y + simVel.y * tRemaining };
            DrawLineEx(simPos, endPos, 2.0f, lineColor);
            break;
        }

        // Draw the segment line
        Vector2 endPos = (Vector2){ simPos.x + simVel.x * t, simPos.y + simVel.y * t };
        
        // Dotted/dashed look: we can draw a solid thin line or draw a series of dots.
        // Let's draw a nice thin line and a dot at the bounce point
        DrawLineEx(simPos, endPos, 1.5f, lineColor);
        DrawCircleV(endPos, 3.0f, lineColor);

        // Advance simulation
        distAccum += segmentDist;
        simPos = endPos;
        
        // Apply velocity reflection
        if (t == tWallX) {
            simVel.x = nextVelX;
        } else {
            simVel.x = nextVelX;
            simVel.y = nextVelY;
            
            // If it hits the bottom screen wall (not paddle), terminate trajectory
            if (endPos.y >= screenHeight - radius - 1.0f) {
                break;
            }
        }
    }
}
