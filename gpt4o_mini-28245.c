//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81        // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01 // Time step for the simulation (seconds)

typedef struct {
    double x;         // X position
    double y;         // Y position
    double vx;       // X velocity
    double vy;       // Y velocity
    double mass;     // Mass of the particle
} Particle;

void initializeParticle(Particle* p, double x, double y, double vx, double vy, double mass) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->mass = mass;
}

void updateParticle(Particle* p, double time_step) {
    p->x += p->vx * time_step;
    p->y += p->vy * time_step;
    
    // Apply gravity
    p->vy -= G * time_step;

    // Check boundaries
    if (p->y <= 0) { // Ground hit
        p->y = 0; // Reset to ground level
        p->vy *= -0.8; // Bounce with energy loss
    }
}

void printParticleState(int step, Particle* p) {
    printf("Step: %d | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
            step, p->x, p->y, p->vx, p->vy);
}

int main() {
    double initial_x = 0.0;
    double initial_y = 100.0; // Starting height (m)
    double initial_vx = 5.0;   // Horizontal velocity (m/s)
    double initial_vy = 0.0;   // Initial vertical velocity (m/s)
    double mass = 1.0;         // Mass of the particle (kg)

    Particle p;
    initializeParticle(&p, initial_x, initial_y, initial_vx, initial_vy, mass);

    int max_steps = 1000; // Maximum number of simulation steps
    printf("Starting Particle Simulation:\n");
    for (int step = 0; step < max_steps; step++) {
        printParticleState(step, &p);
        updateParticle(&p, TIME_STEP);
        // Sleep for a short duration to visualize the output
        struct timespec req, rem;
        req.tv_sec = 0;
        req.tv_nsec = 100000000; // 100 milliseconds
        nanosleep(&req, &rem);
    }

    printf("Simulation ended.\n");
    return 0;
}