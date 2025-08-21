//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define G 9.81  // Acceleration due to gravity
#define DT 0.01 // Time step
#define MAX_STEPS 1000 // Maximum number of simulation steps
#define MASSES_COUNT 5 // Number of masses in the simulation

typedef struct {
    double x, y;   // Position
    double vx, vy; // Velocity
    double mass;   // Mass
} Particle;

void initialize_particles(Particle particles[]) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < MASSES_COUNT; i++) {
        particles[i].x = (rand() % 100) / 10.0; // Random x position
        particles[i].y = (rand() % 100) / 10.0; // Random y position
        particles[i].vx = (rand() % 20 - 10) / 10.0; // Random x velocity
        particles[i].vy = (rand() % 20 - 10) / 10.0; // Random y velocity
        particles[i].mass = (rand() % 5 + 1); // Random mass between 1 and 5
    }
}

void update_particles(Particle particles[], double timestep) {
    for (int i = 0; i < MASSES_COUNT; i++) {
        // Update velocity with gravity
        particles[i].vy -= G * timestep;

        // Update position with velocity
        particles[i].x += particles[i].vx * timestep;
        particles[i].y += particles[i].vy * timestep;

        // Paranoia: Ensure particles do not move off-grid
        if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx = fabs(particles[i].vx); // Reflect velocity
        }
        if (particles[i].x > 10) {
            particles[i].x = 10;
            particles[i].vx = -fabs(particles[i].vx);
        }
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = fabs(particles[i].vy);
        }
        if (particles[i].y > 10) {
            particles[i].y = 10;
            particles[i].vy = -fabs(particles[i].vy);
        }
    }
}

void print_particles(const Particle particles[]) {
    printf("Particle Positions and Velocities:\n");
    for (int i = 0; i < MASSES_COUNT; i++) {
        printf("Particle %d -> Position: (%.2f, %.2f), Velocity: (%.2f, %.2f), Mass: %.2f\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
}

int main() {
    Particle particles[MASSES_COUNT];
    initialize_particles(particles);

    printf("Initial State of Particles:\n");
    print_particles(particles);

    for (int step = 0; step < MAX_STEPS; step++) {
        update_particles(particles, DT);
        printf("\nAfter Step %3d:\n", step);
        print_particles(particles);
        
        // Paranoia: Check for collisions (not implemented for simplicity)
        // Keep your eyes peeled, you never know when things might go wrong!
        
        usleep(100000); // Sleep to simulate time passing (100 ms)
    }

    printf("\nSimulation completed! Proceed with utmost caution.\n");
    return 0;
}