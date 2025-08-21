//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01 // time step for the simulation (in seconds)
#define GROUND_LEVEL 0.0 // y = 0 is considered the ground level

typedef struct {
    double x;          // x position
    double y;          // y position
    double vx;         // x velocity
    double vy;         // y velocity
    double radius;     // radius of the object
} Object;

void update(Object *obj) {
    // Update velocity with gravitational force
    obj->vy -= G * TIME_STEP;
    
    // Update position with current velocity
    obj->x += obj->vx * TIME_STEP;
    obj->y += obj->vy * TIME_STEP;
    
    // Check for ground collision
    if (obj->y < GROUND_LEVEL) {
        obj->y = GROUND_LEVEL;
        obj->vy = -obj->vy * 0.7; // bounce with 70% of the initial velocity
    }
}

void display(Object *obj) {
    // Clear the console
    printf("\033[H\033[J"); 
    // Print Object Position
    printf("Object Position: (x: %.2f, y: %.2f)\n", obj->x, obj->y);
    printf("Velocity: (vx: %.2f, vy: %.2f)\n", obj->vx, obj->vy);
}

int main() {
    Object ball;
    ball.x = 0.0; // Start at the center
    ball.y = 150.0; // Start above ground
    ball.vx = 10.0; // Initial horizontal velocity
    ball.vy = 0.0; // Initial vertical velocity
    ball.radius = 5.0; // Radius of the ball

    int iterations = 0;
    while (iterations < 500) { // Limit the number of iterations
        update(&ball);
        display(&ball);
        usleep(100000); // Sleep for 0.1 seconds
        iterations++;
    }

    printf("Final Position: (x: %.2f, y: %.2f)\n", ball.x, ball.y);
    printf("Simulation ended after %d iterations.\n", iterations);
    return 0;
}