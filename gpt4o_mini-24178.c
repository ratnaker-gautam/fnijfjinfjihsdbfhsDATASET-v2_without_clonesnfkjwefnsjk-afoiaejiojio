//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY 9.81  // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1 // Time step for simulation (seconds)
#define AIR_RESISTANCE 0.05 // Air resistance coefficient

typedef struct {
    double x;
    double y;
    double velocityX;
    double velocityY;
} Object;

void initializeObject(Object *obj, double startX, double startY, double startVelocityX, double startVelocityY) {
    obj->x = startX;
    obj->y = startY;
    obj->velocityX = startVelocityX;
    obj->velocityY = startVelocityY;
}

void updateObject(Object *obj) {
    // Apply gravity
    obj->velocityY -= GRAVITY * TIME_STEP;

    // Apply air resistance
    obj->velocityX -= obj->velocityX * AIR_RESISTANCE * TIME_STEP;
    obj->velocityY -= obj->velocityY * AIR_RESISTANCE * TIME_STEP;

    // Update position
    obj->x += obj->velocityX * TIME_STEP;
    obj->y += obj->velocityY * TIME_STEP;
}

void displayObject(Object *obj) {
    printf("Position: X: %.2f, Y: %.2f | Velocity: Vx: %.2f, Vy: %.2f\n", obj->x, obj->y, obj->velocityX, obj->velocityY);
}

int main() {
    // Create a bouncing ball
    Object ball;
    initializeObject(&ball, 0.0, 10.0, 5.0, 5.0); // Start at (0, 10) with velocities in the x and y direction

    // Simulation loop
    printf("Starting physics simulation! Press Ctrl+C to stop.\n");
    while (ball.y >= 0) {
        displayObject(&ball);
        updateObject(&ball);
        // Check for ground collision
        if (ball.y <= 0) {
            ball.y = 0; // Reset position to ground
            ball.velocityY = -ball.velocityY * 0.8; // Reverse energy with a bounce effect
            ball.velocityX *= 0.9; // Dampen the x-velocity for realism
        }
        usleep(100000); // Wait for 0.1 seconds
    }

    printf("Ball has hit the ground and is no longer bouncing.\n");
    return 0;
}