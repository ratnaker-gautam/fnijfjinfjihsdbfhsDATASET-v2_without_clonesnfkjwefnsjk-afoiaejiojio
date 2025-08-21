//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define GRAVITY 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1 // Time step (s)
#define INITIAL_HEIGHT 10.0 // Initial height (m)
#define ENERGY_LOSS 0.7 // Energy lost per bounce (bounce coefficient)

typedef struct {
    double height;
    double velocity;
    double time;
} Ball;

void initializeBall(Ball *ball) {
    ball->height = INITIAL_HEIGHT;
    ball->velocity = 0.0;
    ball->time = 0.0;
}

void updateBall(Ball *ball) {
    // Calculate new velocity and height
    ball->velocity += GRAVITY * TIME_STEP;
    ball->height -= ball->velocity * TIME_STEP;

    // Check for bounce
    if (ball->height <= 0) {
        ball->height = 0; // Reset height at the floor
        ball->velocity = -ball->velocity * ENERGY_LOSS; // Reverse velocity and lose energy
    }
    
    ball->time += TIME_STEP; // Update time
}

void displayState(const Ball *ball) {
    printf("Time: %.2f s | Height: %.2f m | Velocity: %.2f m/s\n", 
           ball->time, ball->height, ball->velocity);
}

int main() {
    Ball ball;
    initializeBall(&ball);
    
    printf("Bouncing Ball Simulation (Press Ctrl+C to exit)\n\n");
    
    while (1) {
        updateBall(&ball);
        displayState(&ball);
        usleep(100000); // Sleep for 0.1 seconds (100 ms) for visual effect
    }

    return 0;
}