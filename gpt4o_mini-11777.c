//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For sleep function
#include <time.h>   // For random seed

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time step for the simulation (seconds)
#define MAX_SIMS 100 // Max number of bounces

typedef struct {
    double x;      // Horizontal position
    double y;      // Vertical position
    double vy;     // Vertical velocity
    double mass;   // Mass of the ball
} Ball;

void initializeBall(Ball *ball, double initialX, double initialY, double initialVelocity, double mass) {
    ball->x = initialX;
    ball->y = initialY;
    ball->vy = initialVelocity;
    ball->mass = mass;
}

void updateBallPosition(Ball *ball) {
    // Update position using current velocity and time step
    ball->y += ball->vy * DT;
}

void applyGravity(Ball *ball) {
    // Velocity changes due to gravity
    ball->vy -= G * DT;   
}

void handleCollision(Ball *ball) {
    if (ball->y <= 0) { // Ground level
        ball->y = 0; // Reset position to ground level
        ball->vy *= -0.8; // Reverse velocity and lose some energy
    }
}

void simulateBallBounce(Ball *ball) {
    int bounceCount = 0;
    while (bounceCount < MAX_SIMS && ball->vy < 0) {
        applyGravity(ball);
        updateBallPosition(ball);
        handleCollision(ball);
        
        // Print current status
        printf("Bounce %d: Position (x: %.2f, y: %.2f), Velocity (vy: %.2f)\n", 
                bounceCount + 1, ball->x, ball->y, ball->vy);
        
        usleep(100000); // Sleep for 0.1 seconds
        bounceCount++;
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    Ball ball;

    // Initialize the ball's starting conditions
    double startPositionX = 0.0;
    double startPositionY = rand() % 50 + 10; // Random height between 10 and 60
    double initialVelocity = rand() % 20 + 10; // Random initial upward velocity between 10 and 30
    double ballMass = 5.0; // Mass in kg

    initializeBall(&ball, startPositionX, startPositionY, initialVelocity, ballMass);

    printf("Let's watch the bouncing ball in action!\n");
    printf("Initial Position: (x: %.2f, y: %.2f), Initial Velocity: %.2f, Mass: %.2fkg\n",
           ball.x, ball.y, initialVelocity, ballMass);

    simulateBallBounce(&ball);

    printf("The bouncing ball simulation has ended!\n");
    return 0;
}