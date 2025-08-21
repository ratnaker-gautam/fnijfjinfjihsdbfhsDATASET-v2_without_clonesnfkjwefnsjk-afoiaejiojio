//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRAVITY 9.81  // Acceleration due to gravity (m/s^2)
#define TIME_STEP 1.0 // Time step for each iteration (in seconds)
#define GROUND_LEVEL 0.0 // Ground level in y-axis
#define INITIAL_VELOCITY 20.0 // Initial upward velocity (m/s)
#define BOUNCE_LOSS 0.8 // Energy loss on bounce (0 < loss < 1)

typedef struct {
    float x; // x position
    float y; // y position
    float velocity; // velocity in the y direction
    unsigned int time; // time in seconds
} Ball;

void update_ball(Ball *ball) {
    // Update the position based on current velocity
    ball->y += ball->velocity * TIME_STEP;

    // Update the velocity based on gravity
    ball->velocity -= GRAVITY * TIME_STEP;

    // Check for collision with the ground
    if (ball->y < GROUND_LEVEL) {
        ball->y = GROUND_LEVEL;
        ball->velocity = -ball->velocity * BOUNCE_LOSS; // Reverse velocity and apply bounce loss
    }
}

void print_state(const Ball *ball) {
    printf("Time: %u s | Position: (%.2f, %.2f) m | Velocity: %.2f m/s\n", 
           ball->time, ball->x, ball->y, ball->velocity);
}

int main() {
    Ball ball;
    ball.x = 0.0; // Start at origin on x-axis
    ball.y = INITIAL_VELOCITY; // Start above ground level
    ball.velocity = INITIAL_VELOCITY; // Initial upward velocity
    ball.time = 0; // Start time at 0
    
    printf("Starting the bouncing ball simulation...\n");
    
    while (ball.time < 30) { // Run the simulation for 30 seconds
        print_state(&ball);
        update_ball(&ball);
        ball.time += 1; // Increment time
        sleep(1); // Pause for a second to simulate real-time
    }
    
    printf("Simulation ended after 30 seconds.\n");

    return 0;
}