#include "ball.h"
#include "brick.h" // Include brick.h to read Brick properties in trajectory simulation
#include <math.h>

// Static helper to resolve ray-AABB intersection for trajectory prediction
static double RayCollideWithRec(Vector2 pos, Vector2 vel, Rectangle rect, Vector2 *normal)
{
    double tNearX = (rect.x - pos.x) / vel.x;
    double tFarX = (rect.x + rect.width - pos.x) / vel.x;
    if (vel.x == 0.0) {
        if (pos.x < rect.x || pos.x > rect.x + rect.width) return -1.0;
        tNearX = -INFINITY;
        tFarX = INFINITY;
    }
    if (tNearX > tFarX) { double tmp = tNearX; tNearX = tFarX; tFarX = tmp; }

    double tNearY = (rect.y - pos.y) / vel.y;
    double tFarY = (rect.y + rect.height - pos.y) / vel.y;
    if (vel.y == 0.0) {
        if (pos.y < rect.y || pos.y > rect.y + rect.height) return -1.0;
        tNearY = -INFINITY;
        tFarY = INFINITY;
    }
    if (tNearY > tFarY) { double tmp = tNearY; tNearY = tFarY; tFarY = tmp; }

    if (tNearX > tFarY || tNearY > tFarX) return -1.0;

    double tHit = fmax(tNearX, tNearY);
    double tFar = fmin(tFarX, tFarY);

    if (tHit < 0.0) return -1.0;
    if (tFar < 0.0) return -1.0;

    // Calculate normal vector at hit point
    if (normal) {
        if (tNearX > tNearY) {
            if (vel.x < 0.0) *normal = (Vector2){ 1.0f, 0.0f };
            else *normal = (Vector2){ -1.0f, 0.0f };
        } else {
            if (vel.y < 0.0) *normal = (Vector2){ 0.0f, 1.0f };
            else *normal = (Vector2){ 0.0f, -1.0f };
        }
    }

    return tHit;
}

void BallInit(Ball *ball, double screenWidth, double screenHeight)
{
    (void)screenWidth;
    (void)screenHeight;
    ball->position = (Vector2){ 0.0f, 0.0f };
    ball->velocity = (Vector2){ 0.0f, 0.0f };
    ball->radius = 8.0;
    ball->color = (Color){ 0xff, 0xc0, 0x00, 0xff }; // Vibrant gold/yellow
    ball->active = false;
}

void BallLaunch(Ball *ball, const Player *player)
{
    ball->active = true;
    ball->position = (Vector2){
        player->position.x + player->size.x / 2.0f,
        player->position.y - (float)ball->radius - 2.0f // Position slightly above paddle to avoid immediate collision
    };
    ball->velocity = (Vector2){ 0.0f, -720.0f }; // Shoot straight up (covers 720px height in 1s)
}

void BallUpdate(Ball *ball, double screenWidth, double screenHeight, double deltaTime)
{
    if (!ball->active) {
        return;
    }

    ball->position.x += (float)(ball->velocity.x * deltaTime);
    ball->position.y += (float)(ball->velocity.y * deltaTime);

    // Bounce off left and right walls (only bounce if moving towards the wall to prevent getting stuck)
    if ((ball->position.x - ball->radius <= 0.0 && ball->velocity.x < 0.0) || 
        (ball->position.x + ball->radius >= screenWidth && ball->velocity.x > 0.0)) {
        ball->velocity.x *= -1.0f;
    }

    // Bounce off the top wall (ceiling)
    if (ball->position.y - ball->radius <= 0.0 && ball->velocity.y < 0.0) {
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

    if (CheckCollisionCircleRec(ball->position, (float)ball->radius, paddleRec)) {
        // Position the ball just above the paddle to prevent getting stuck
        ball->position.y = player->position.y - (float)ball->radius;

        // Bouncing direction depends on where the ball hits the paddle (Hit Factor)
        // Range: -1.0 (far left edge) to 1.0 (far right edge)
        double paddleCenterX = player->position.x + player->size.x / 2.0;
        double hitFactor = (ball->position.x - paddleCenterX) / (player->size.x / 2.0);

        // Clamp hitFactor to prevent extremely shallow horizontal bounce angles
        if (hitFactor < -0.85) hitFactor = -0.85;
        if (hitFactor > 0.85) hitFactor = 0.85;

        // Preserve the magnitude (speed) of the ball's velocity
        double speed = sqrt(ball->velocity.x * ball->velocity.x + ball->velocity.y * ball->velocity.y);
        
        // Calculate new velocity vector based on hit factor
        ball->velocity.x = (float)(speed * hitFactor);
        // Make sure it goes upwards (negative y)
        ball->velocity.y = (float)(-sqrt(speed * speed - ball->velocity.x * ball->velocity.x));
    }
}

void BallDraw(const Ball *ball)
{
    if (!ball->active) {
        return;
    }
    DrawCircleV(ball->position, (float)ball->radius, ball->color);
}

void BallDrawTrajectory(const Ball *ball, const Player *player, const void *bricks, int brickCount, double screenWidth, double screenHeight)
{
    if (!ball->active) {
        return;
    }

    const Brick *brickList = (const Brick *)bricks;

    // Local copy of brick health to dynamically track destroyed bricks within simulation
    // Max capacity bound to BRICK_ROWS * BRICK_COLS (72)
    int simBrickHealth[72];
    int count = brickCount > 72 ? 72 : brickCount;
    for (int i = 0; i < count; ++i) {
        simBrickHealth[i] = brickList[i].health;
    }

    Vector2 simPos = ball->position;
    Vector2 simVel = ball->velocity;
    double radius = ball->radius;
    
    int maxBounces = 3;
    double maxDist = 1500.0;
    double distAccum = 0.0;
    
    // Transparent version of the ball color (gold/yellow with 120 alpha)
    Color lineColor = (Color){ ball->color.r, ball->color.g, ball->color.b, 120 };

    for (int b = 0; b < maxBounces && distAccum < maxDist; ++b) {
        // 1. Check side walls
        double tWallX = INFINITY;
        double nextVelX = simVel.x;
        
        if (simVel.x < 0.0) {
            tWallX = (radius - simPos.x) / simVel.x;
            nextVelX = -simVel.x;
        } else if (simVel.x > 0.0) {
            tWallX = (screenWidth - radius - simPos.x) / simVel.x;
            nextVelX = -simVel.x;
        }

        // 2. Check top wall (ceiling)
        double tWallY = INFINITY;
        double nextVelY = simVel.y;
        
        if (simVel.y < 0.0) {
            tWallY = (radius - simPos.y) / simVel.y;
            nextVelY = -simVel.y;
        } else if (simVel.y > 0.0) {
            // Check bottom screen edge (lost ball)
            tWallY = (screenHeight - radius - simPos.y) / simVel.y;
        }

        // 3. Check paddle collision
        double tPaddle = INFINITY;
        double paddleVelX = simVel.x;
        double paddleVelY = simVel.y;
        
        if (simVel.y > 0.0) {
            double tp = (player->position.y - radius - simPos.y) / simVel.y;
            if (tp > 0.0) {
                double intersectX = simPos.x + simVel.x * tp;
                if (intersectX >= player->position.x && intersectX <= player->position.x + player->size.x) {
                    tPaddle = tp;
                    
                    double paddleCenterX = player->position.x + player->size.x / 2.0;
                    double hitFactor = (intersectX - paddleCenterX) / (player->size.x / 2.0);
                    if (hitFactor < -0.85) hitFactor = -0.85;
                    if (hitFactor > 0.85) hitFactor = 0.85;
                    
                    double speed = sqrt(simVel.x * simVel.x + simVel.y * simVel.y);
                    paddleVelX = speed * hitFactor;
                    paddleVelY = -sqrt(speed * speed - paddleVelX * paddleVelX);
                }
            }
        }

        // 4. Check brick collisions
        double tBrick = INFINITY;
        int hitBrickIndex = -1;
        Vector2 brickNormal = { 0.0f, 0.0f };

        for (int i = 0; i < count; ++i) {
            if (simBrickHealth[i] <= 0) continue;

            Rectangle expanded = {
                (float)(brickList[i].rect.x - radius),
                (float)(brickList[i].rect.y - radius),
                (float)(brickList[i].rect.width + 2.0 * radius),
                (float)(brickList[i].rect.height + 2.0 * radius)
            };

            Vector2 norm = { 0.0f, 0.0f };
            double tb = RayCollideWithRec(simPos, simVel, expanded, &norm);
            if (tb >= 0.0 && tb < tBrick) {
                tBrick = tb;
                hitBrickIndex = i;
                brickNormal = norm;
            }
        }

        // Find the absolute minimum collision time among all items
        double t = fmin(fmin(tWallX, tWallY), fmin(tPaddle, tBrick));
        if (t == INFINITY || t <= 0.0) {
            break;
        }

        // Calculate distance for this segment
        double segmentDist = sqrt(simVel.x * simVel.x + simVel.y * simVel.y) * t;
        
        // If it exceeds the maximum path limit, cap the segment and stop
        if (distAccum + segmentDist > maxDist) {
            double remainingDist = maxDist - distAccum;
            double tRemaining = remainingDist / sqrt(simVel.x * simVel.x + simVel.y * simVel.y);
            Vector2 endPos = (Vector2){ (float)(simPos.x + simVel.x * tRemaining), (float)(simPos.y + simVel.y * tRemaining) };
            DrawLineEx(simPos, endPos, 2.0f, lineColor);
            break;
        }

        // Draw the segment line
        Vector2 endPos = (Vector2){ (float)(simPos.x + simVel.x * t), (float)(simPos.y + simVel.y * t) };
        
        // Dotted/dashed look
        DrawLineEx(simPos, endPos, 1.5f, lineColor);
        DrawCircleV(endPos, 3.0f, lineColor);

        // Advance simulation
        distAccum += segmentDist;
        simPos = endPos;
        
        // Apply velocity reflection based on which object was hit
        if (t == tBrick) {
            simBrickHealth[hitBrickIndex]--; // Damage the brick temporarily inside simulation
            if (brickNormal.x != 0.0f) {
                simVel.x = (float)(-simVel.x);
            } else {
                simVel.y = (float)(-simVel.y);
            }
        } else if (t == tPaddle) {
            simVel.x = (float)paddleVelX;
            simVel.y = (float)paddleVelY;
        } else if (t == tWallX) {
            simVel.x = (float)nextVelX;
        } else {
            simVel.y = (float)nextVelY;
            // If it hits the bottom screen wall (not paddle), terminate trajectory
            if (endPos.y >= screenHeight - radius - 1.0f) {
                break;
            }
        }
    }
}
