//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PARTICLES 100
#define TIME_STEP 0.01
#define GRAVITY 9.81
#define DOOR_WIDTH 5.0
#define DOOR_HEIGHT 2.0
#define BASE_VELOCITY 20.0

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

Particle particles[NUM_PARTICLES];

void initializeParticles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (rand() % 10) + 1; // Random x position [1, 10]
        particles[i].y = (rand() % 10);      // Random y position [0, 9]
        particles[i].vx = ((rand() % 100) / 100.0) * BASE_VELOCITY; // Random velocity [0, BASE_VELOCITY]
        particles[i].vy = ((rand() % 100) / 100.0) * BASE_VELOCITY; // Random velocity [0, BASE_VELOCITY]
    }
}

void simulateGravity() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vy -= GRAVITY * TIME_STEP; // Also simulate falling down
        particles[i].y += particles[i].vy * TIME_STEP;
        particles[i].x += particles[i].vx * TIME_STEP;

        // Keep particles within bounds
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy *= -1; // Bounce back
        }
        if (particles[i].y > DOOR_HEIGHT) {
            particles[i].y = DOOR_HEIGHT;
            particles[i].vy *= -1; // Bounce back
        }
        if (particles[i].x < 0 || particles[i].x > DOOR_WIDTH) {
            particles[i].vx *= -1; // Bounce back from walls
        }
    }
}

void printParticles() {
    system("clear"); // Clear screen for next frame
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
            i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initializeParticles();

    // Simulate the physics
    printf("Simulation starting! Buckle up!\n");

    while (1) { // Infinite loop for the simulation
        simulateGravity();
        printParticles();
        usleep(100000); // Sleep for 0.1 seconds (100 milliseconds)
    }

    return 0;
}