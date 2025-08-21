//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define TIMESTEP 0.01
#define NUM_PARTICLES 5

typedef struct {
    float x, y;     // position
    float vx, vy;   // velocity
    float mass;     // mass
} Particle;

void initialize_particles(Particle *particles, int count) {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % 100;         // Random initial position x
        particles[i].y = rand() % 100 + 50;    // Random initial position y (above the ground)
        particles[i].vx = (rand() % 100) / 10.0 - 5.0; // Random velocity x
        particles[i].vy = (rand() % 100) / 10.0 - 5.0; // Random velocity y
        particles[i].mass = (rand() % 50 + 1); // Random mass
    }
}

void update_particles(Particle *particles, int count) {
    for (int i = 0; i < count; i++) {
        // Update velocity
        particles[i].vy -= GRAVITY * TIMESTEP; // Apply gravity
        // Update position
        particles[i].x += particles[i].vx * TIMESTEP;
        particles[i].y += particles[i].vy * TIMESTEP;

        // Collision with ground
        if (particles[i].y <= 0) {
            particles[i].y = 0; // Reset position to ground level
            particles[i].vy = -particles[i].vy * 0.5; // Reverse and dampen velocity
        }
    }
}

void print_particles(const Particle *particles, int count) {
    for (int i = 0; i < count; i++) {
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f) Mass(%.2f)\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    int steps = 100; // Number of simulation steps

    initialize_particles(particles, NUM_PARTICLES);

    printf("Initial state of particles:\n");
    print_particles(particles, NUM_PARTICLES);

    for (int t = 0; t < steps; t++) {
        update_particles(particles, NUM_PARTICLES);
        printf("\nState after %.2f seconds:\n", (t + 1) * TIMESTEP);
        print_particles(particles, NUM_PARTICLES);
        usleep(100000); // Pause for a short amount of time for visualization
    }

    return 0;
}