//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01
#define NUM_BALLS 5
#define MAX_X 100.0
#define MAX_Y 100.0

typedef struct {
    double x, y;        // Position
    double vx, vy;     // Velocity
    double radius;     // Radius
    int color;         // Color identifier (for fun)
} Ball;

void initializeBall(Ball *ball, double radius) {
    ball->radius = radius;
    ball->x = rand() % (int)(MAX_X - 2 * radius) + radius;
    ball->y = (rand() % (int)(MAX_Y - 2 * radius) + radius) + MAX_Y / 4;
    ball->vx = (rand() % 200 - 100) / 10.0; // Random horizontal velocity
    ball->vy = (rand() % 100) / 10.0;       // Initial upward velocity
    ball->color = rand() % 7;                // 7 different colors (just identifier)
}

void updatePosition(Ball *ball) {
    ball->vy -= GRAVITY * TIME_STEP; // Update vertical velocity due to gravity
    ball->x += ball->vx * TIME_STEP;  // Update horizontal position
    ball->y += ball->vy * TIME_STEP;  // Update vertical position

    // Collision with ground
    if (ball->y - ball->radius < 0) {
        ball->y = ball->radius; // Reset to ground level
        ball->vy *= -0.8; // Bounce back with some energy loss
    }

    // Collision with walls
    if (ball->x - ball->radius < 0 || ball->x + ball->radius > MAX_X) {
        ball->vx *= -0.8; // Reverse velocity on wall
        ball->x = fmax(ball->radius, fmin(ball->x, MAX_X - ball->radius));
    }  
}

void displayBall(const Ball *ball, int step) {
    printf("Time Step: %d | ", step);
    printf("Ball Position -> X: %.2f, Y: %.2f | ", ball->x, ball->y);
    printf("Velocity -> Vx: %.2f, Vy: %.2f | ", ball->vx, ball->vy);
    printf("Radius: %.2f\n", ball->radius);
}

int main() {
    srand(time(0));

    Ball balls[NUM_BALLS];
    
    for (int i = 0; i < NUM_BALLS; i++) {
        initializeBall(&balls[i], 1.0 + rand() % 3); // Radius between 1 to 3
    }

    for (int step = 0; step < 1000; step++) {
        printf("\nStep %d\n", step);
        for (int i = 0; i < NUM_BALLS; i++) {
            updatePosition(&balls[i]);
            displayBall(&balls[i], step);
        }
        usleep(100000); // Pause for 0.1 seconds to simulate real-time
    }

    return 0;
}