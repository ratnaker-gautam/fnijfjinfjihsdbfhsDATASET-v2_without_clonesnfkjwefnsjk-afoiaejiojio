//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define G 9.81        // Acceleration due to gravity (m/s^2)
#define DT 0.1        // Time step for simulation (seconds)
#define BOUNCE_DAMP 0.8 // Coefficient of restitution (bounce energy loss)
#define MAX_HEIGHT 20 // Maximum height for the ball (meters)
#define INITIAL_VELOCITY 0 // Initial upward velocity (m/s)

typedef struct {
    float height;
    float velocity;
    int time;
} Ball;

void update_ball(Ball *ball) {
    // Update velocity due to gravity
    ball->velocity -= G * DT;

    // Update height based on the current velocity
    ball->height += ball->velocity * DT;

    // Check for bounce
    if (ball->height <= 0) {
        ball->height = 0; // Reset height to ground level
        ball->velocity = -ball->velocity * BOUNCE_DAMP; // Reverse velocity with energy loss
    }

    // Increment time
    ball->time += DT;
}

void display_ball(const Ball *ball) {
    printf("Time: %.1fs\tHeight: %.2fm\tVelocity: %.2fm/s\n", 
            ball->time * DT, ball->height, ball->velocity);
}

int main() {
    Ball ball;
    ball.height = 5.0; // Initialize height
    ball.velocity = INITIAL_VELOCITY; // Start with initial velocity
    ball.time = 0; // Start at time 0

    printf("Bouncing Ball Simulation\n");
    printf("Press Ctrl+C to exit the simulation.\n\n");

    while (ball.height >= 0) {
        update_ball(&ball);
        display_ball(&ball);
        usleep(100000); // Sleep for 0.1 second to slow down the output
    }

    printf("The ball has stopped bouncing.\n");
    return 0;
}