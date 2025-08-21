//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define G 9.81           // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1    // Time step for simulation (s)
#define NUM_POINTS 100   // Number of trajectory points
#define SIM_DURATION 10  // Duration of simulation (s)

typedef struct {
    double x;      // x position
    double y;      // y position
    double vx;     // x velocity
    double vy;     // y velocity
} Particle;

void printParticle(Particle p) {
    printf("Particle at (%.2f, %.2f) with velocity (%.2f, %.2f)\n", p.x, p.y, p.vx, p.vy);
}

void simulateProjectileMotion(Particle *p) {
    int steps = (int)(SIM_DURATION / TIME_STEP);
    double trajectory[NUM_POINTS][2]; // Store trajectory points

    for (int i = 0; i < steps; i++) {
        p->x += p->vx * TIME_STEP; // Update position
        p->y += p->vy * TIME_STEP; // Update position

        // Update vertical velocity
        p->vy -= G * TIME_STEP;

        // Store trajectory for visualization
        if (i < NUM_POINTS) {
            trajectory[i][0] = p->x;
            trajectory[i][1] = p->y;
        }

        // Print each step for debugging purposes
        printParticle(*p);
        
        // Sleep to simulate real-time updates
        usleep(100000); // Sleep for 100ms
    }

    // Display trajectory points
    printf("\nTrajectory Points:\n");
    for (int i = 0; i < NUM_POINTS; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, trajectory[i][0], trajectory[i][1]);
    }
}

int main() {
    Particle p;

    // Initialize particle properties
    p.x = 0.0;           // Initial x position
    p.y = 0.0;           // Initial y position
    p.vx = 5.0;          // Initial x velocity (m/s)
    p.vy = 15.0;         // Initial y velocity (m/s)

    printf("Launching projectile from (%.2f, %.2f) with velocity (%.2f, %.2f)\n", p.x, p.y, p.vx, p.vy);

    // Run the simulation
    simulateProjectileMotion(&p);

    return 0;
}