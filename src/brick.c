#include "brick.h"
#include "utils.h"
#include <stdlib.h>
#include <math.h>

void BricksInit(Brick *bricks, int rows, int cols, double screenWidth)
{
    double marginX = 60.0;
    double marginY = 80.0;
    double spacingX = 8.0;
    double spacingY = 8.0;
    
    // Calculate brick dimensions dynamically based on screen width
    double totalWidthForBricks = screenWidth - (2.0 * marginX);
    double brickWidth = (totalWidthForBricks - ((cols - 1) * spacingX)) / cols;
    double brickHeight = 26.0;

    // Aesthetic color palette for health tiers
    Color colorTier3 = (Color){ 0xf0, 0x62, 0x92, 0xff }; // Rose pink
    Color colorTier2 = (Color){ 0xff, 0xb7, 0x4d, 0xff }; // Soft orange
    Color colorTier1 = (Color){ 0x4d, 0xd0, 0xe1, 0xff }; // Cyan

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int index = r * cols + c;
            Brick *brick = &bricks[index];

            brick->rect = (Rectangle){
                (float)(marginX + c * (brickWidth + spacingX)),
                (float)(marginY + r * (brickHeight + spacingY)),
                (float)brickWidth,
                (float)brickHeight
            };

            // Procedural generation:
            // - Top row (row 0) is always complete for visual framing
            // - Other rows have a 15% chance of containing gaps for a more interesting, fractured design
            double gapChance = (r == 0) ? 0.0 : 0.15;

            if (GetRandChance(gapChance)) {
                brick->health = 0;
                brick->maxHealth = 0;
                brick->color = BLANK;
            } else {
                // Tier assignment based on row index
                if (r == 0 || r == 1) {
                    brick->health = 3;
                    brick->color = colorTier3;
                } else if (r == 2 || r == 3) {
                    brick->health = 2;
                    brick->color = colorTier2;
                } else {
                    brick->health = 1;
                    brick->color = colorTier1;
                }
                brick->maxHealth = brick->health;
            }
        }
    }
}

void BricksCollideWithBall(Brick *bricks, int count, Ball *ball)
{
    if (!ball->active) return;

    for (int i = 0; i < count; ++i) {
        Brick *brick = &bricks[i];
        if (brick->health <= 0) continue;

        if (CheckCollisionCircleRec(ball->position, (float)ball->radius, brick->rect)) {
            // Reduce health
            brick->health--;

            // Color shift on hit (reflecting damage tier)
            if (brick->health == 2) {
                brick->color = (Color){ 0xff, 0xb7, 0x4d, 0xff }; // Shift to Orange
            } else if (brick->health == 1) {
                brick->color = (Color){ 0x4d, 0xd0, 0xe1, 0xff }; // Shift to Cyan
            }

            // Calculate closest point on brick to resolve collision normals
            double closestX = Clamp(ball->position.x, brick->rect.x, brick->rect.x + brick->rect.width);
            double closestY = Clamp(ball->position.y, brick->rect.y, brick->rect.y + brick->rect.height);

            double distanceX = ball->position.x - closestX;
            double distanceY = ball->position.y - closestY;

            // Bounce the ball depending on which side it hit
            if (fabs(distanceX) > fabs(distanceY)) {
                // Horizontal collision
                ball->velocity.x *= -1.0f;
                // Reposition the ball outside of the brick to prevent sticking
                if (distanceX > 0) ball->position.x = (float)(closestX + ball->radius + 1.0);
                else ball->position.x = (float)(closestX - ball->radius - 1.0);
            } else {
                // Vertical collision
                ball->velocity.y *= -1.0f;
                // Reposition
                if (distanceY > 0) ball->position.y = (float)(closestY + ball->radius + 1.0);
                else ball->position.y = (float)(closestY - ball->radius - 1.0);
            }

            // Only bounce off one brick per frame
            break;
        }
    }
}

void BricksDraw(const Brick *bricks, int count)
{
    for (int i = 0; i < count; ++i) {
        const Brick *brick = &bricks[i];
        if (brick->health <= 0) continue;

        // Premium drawing layout:
        // 1. Draw a semi-transparent drop shadow underneath
        Rectangle shadow = { brick->rect.x + 2.0f, brick->rect.y + 2.0f, brick->rect.width, brick->rect.height };
        DrawRectangleRec(shadow, (Color){ 0, 0, 0, 60 });

        // 2. Draw the main brick body
        DrawRectangleRec(brick->rect, brick->color);
    }
}
