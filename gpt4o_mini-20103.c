//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For usleep
#include <math.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DELAY 100000 // Delay in microseconds for the simulation
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 20

typedef struct {
    float x, y; // Position
    float radius; // Radius of the ball
    float velocity; // Current velocity
    float color; // Color for representation
} Ball;

void initializeBall(Ball *ball, float x, float y, float radius, float velocity) {
    ball->x = x;
    ball->y = y;
    ball->radius = radius;
    ball->velocity = velocity;
    ball->color = (rand() % 7) + 1; // Random color for the ball
}

void drawBall(Ball *ball) {
    printf("\x1b[%dm", (int)ball->color + 30); // Set color based on ball->color
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            if (i == (int)(SCREEN_HEIGHT - ball->y) && j == (int)ball->x) {
                printf("o"); // Draw the ball
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n"); // Move to the next line
    }
    printf("\x1b[0m"); // Reset to default color
}

void updateBall(Ball *ball) {
    ball->y -= ball->velocity; // Update position
    ball->velocity -= G * DELAY / 1000000.0; // Update velocity

    // Check for bounce
    if (ball->y <= ball->radius) {
        ball->y = ball->radius; // Reset position to the ground
        ball->velocity = -ball->velocity * 0.8; // Reverse and dampen the velocity
    }
}

int main() {
    printf("\x1b[2J"); // Clear the screen

    Ball ball;
    initializeBall(&ball, SCREEN_WIDTH / 2, SCREEN_HEIGHT - 5, 1.0, 15.0);

    printf("Welcome to the Bouncing Ball Simulation! \n");
    printf("Press Ctrl+C to quit the simulation. \n");

    while (1) {
        printf("\x1b[H"); // Move cursor to top-left
        drawBall(&ball);
        updateBall(&ball);
        usleep(DELAY); // Sleep for a short duration
    }

    return 0;
}