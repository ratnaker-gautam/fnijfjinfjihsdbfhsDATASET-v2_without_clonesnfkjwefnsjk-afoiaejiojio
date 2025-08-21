//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 9.81       // Gravitational acceleration (m/s^2)
#define TIME_STEP 0.01 // Time step for simulation (s)
#define MAX_TIME 10.0  // Maximum simulation time (s)

typedef struct {
    double x; // Position in x
    double y; // Position in y
    double vx; // Velocity in x
    double vy; // Velocity in y
} Particle;

void initialize_particle(Particle *p, double x, double y, double vx, double vy) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update_particle(Particle *p, double dt) {
    // Update position using velocity
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Update velocity due to gravity
    p->vy -= G * dt;

    // If the particle hits the ground, reverse the y velocity
    if (p->y < 0) {
        p->y = 0; // Ensure the particle is at ground level
        p->vy *= -0.9; // Apply loss of energy on bounce
    }
}

void print_particle_state(const Particle *p, double time) {
    printf("Time: %.2f s, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           time, p->x, p->y, p->vx, p->vy);
}

int main() {
    Particle p;
    double time = 0.0;
    
    // Initialize a particle at position (0, 10) with an initial velocity of (5, 5)
    initialize_particle(&p, 0.0, 10.0, 5.0, 5.0);
    
    printf("Starting simulation of a projectile motion...\n");

    while (time < MAX_TIME) {
        update_particle(&p, TIME_STEP);
        print_particle_state(&p, time);
        time += TIME_STEP;
    }

    printf("Simulation completed!\n");
    return 0;
}