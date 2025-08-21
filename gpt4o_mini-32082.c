//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01 // Time step for the simulation (s)
#define MAX_TIME 10.0 // Maximum time for the simulation (s)
#define NUM_PARTICLES 5 // Number of particles to simulate

typedef struct {
    double x, y;          // Position of the particle
    double vx, vy;       // Velocity of the particle
    double radius;       // Radius of the particle (for visualization, if needed)
} Particle;

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 100; // Random initial x position (0 to 99)
        particles[i].y = rand() % 100; // Random initial y position (0 to 99)
        particles[i].vx = (rand() % 200 - 100) / 10.0; // Random horizontal velocity
        particles[i].vy = (rand() % 200 - 100) / 10.0; // Random vertical velocity
        particles[i].radius = 1.0; // Set a fixed radius for simplicity
    }
}

void update_particle(Particle *p) {
    // Update velocity due to the effect of gravity
    p->vy -= G * TIME_STEP;
    
    // Update position based on velocity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Check for boundary collisions
    if (p->y < 0) {
        p->y = 0; // reflect off ground
        p->vy = -p->vy * 0.8; // lose some energy
    }
    if (p->x < 0 || p->x > 100) {
        p->vx = -p->vx; // reflect off the walls
    }
}

void print_particles(const Particle particles[]) {
    system("clear"); // Clear the terminal for better visualization
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
                i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles);

    double time_elapsed = 0.0;

    while (time_elapsed < MAX_TIME) {
        // Update each particle in the simulation
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
        }

        // Print the current state of particles
        print_particles(particles);

        // Wait for a short duration to create a simulation effect
        usleep(100000); // Sleep for 0.1 seconds
        
        time_elapsed += TIME_STEP;
    }

    return 0;
}