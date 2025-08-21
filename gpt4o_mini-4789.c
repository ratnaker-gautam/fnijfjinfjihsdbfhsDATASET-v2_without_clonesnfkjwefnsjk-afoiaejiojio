//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: real-life
#include <stdio.h>
#include <unistd.h>
#include <math.h>

#define GRAVITY 9.81 // Acceleration due to gravity (m/s^2)
#define BOUNCE_DAMPING 0.75 // Damping factor for the bounce

typedef struct {
    float height; // Current height of the ball (meters)
    float velocity; // Current velocity of the ball (m/s)
} Ball;

void updatePhysics(Ball *ball, float deltaTime) {
    // Update the velocity of the ball based on gravity
    ball->velocity -= GRAVITY * deltaTime;

    // Update the height of the ball based on the velocity
    ball->height += ball->velocity * deltaTime;

    // If the ball hits the ground
    if (ball->height < 0) {
        ball->height = 0; // Set height to ground level
        ball->velocity = -ball->velocity * BOUNCE_DAMPING; // Reverse velocity with damping effect
    }
}

void printBallPosition(float time, Ball *ball) {
    printf("Time: %.2f s, Height: %.2f m, Velocity: %.2f m/s\n", time, ball->height, ball->velocity);
}

int main() {
    Ball ball;
    ball.height = 10.0; // Initial height (meters)
    ball.velocity = 0; // Initial velocity (m/s)
    
    float deltaTime = 0.1; // Time step (seconds)
    float totalSimulationTime = 5.0; // Total time for the simulation (seconds)

    printf("Bouncing Ball Simulation\n");
    printf("Initial height: %.2f m\n", ball.height);
    printf("Damping Factor: %.2f\n", BOUNCE_DAMPING);
    printf("Time (s)    Height (m)    Velocity (m/s)\n");
    
    for (float t = 0; t <= totalSimulationTime; t += deltaTime) {
        updatePhysics(&ball, deltaTime);
        printBallPosition(t, &ball);
        usleep(100000); // Sleep for 100 ms for better visual output
    }

    return 0;
}