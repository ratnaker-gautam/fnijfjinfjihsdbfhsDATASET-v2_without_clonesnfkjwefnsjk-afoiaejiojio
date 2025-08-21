//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Define a structure to represent a particle
typedef struct {
    double x;          // X position
    double y;          // Y position
    double vx;         // Velocity in X direction
    double vy;         // Velocity in Y direction
    double ax;         // Acceleration in X direction
    double ay;         // Acceleration in Y direction
} Particle;

// Function to update particle's position and velocity
void updateParticle(Particle *p, double deltaTime) {
    // Update velocity with acceleration
    p->vx += p->ax * deltaTime;
    p->vy += p->ay * deltaTime;

    // Update position with velocity
    p->x += p->vx * deltaTime;
    p->y += p->vy * deltaTime;
}

// Function to initialize the particle
void initializeParticle(Particle *p, double startX, double startY, double startVx, double startVy, double gravity) {
    p->x = startX;
    p->y = startY;
    p->vx = startVx;
    p->vy = startVy;
    p->ax = 0.0;      // No horizontal acceleration
    p->ay = gravity;  // Vertical acceleration due to gravity
}

// Function to print the particle's current position
void printParticlePosition(Particle *p) {
    printf("Particle position: (%.2f, %.2f)\n", p->x, p->y);
}

int main() {
    const double gravity = -9.81; // Gravity constant
    const double deltaTime = 0.1; // Time step for simulation
    const int steps = 100;         // Number of simulation steps

    // Create and initialize the particle
    Particle particle;
    initializeParticle(&particle, 0.0, 0.0, 10.0, 10.0, gravity);

    printf("Simulating particle motion under gravity:\n");
    for (int i = 0; i < steps; i++) {
        // Update the particle's position and velocity
        updateParticle(&particle, deltaTime);
        
        // Print the current position of the particle
        printParticlePosition(&particle);

        // Sleep for visualization (optional)
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}