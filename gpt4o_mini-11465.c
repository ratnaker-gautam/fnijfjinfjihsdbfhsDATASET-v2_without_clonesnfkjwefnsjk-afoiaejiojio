//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 100
#define TIME_STEP 0.01
#define GRAVITATIONAL_CONSTANT 9.81
#define BOX_SIZE 100.0

typedef struct {
    double x, y; // position
    double vx, vy; // velocity
    double mass; // mass
} Particle;

void initialize_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % (int)BOX_SIZE;
        particles[i].y = rand() % (int)BOX_SIZE;
        particles[i].vx = ((double)rand() / RAND_MAX) * 20 - 10; // Random velocity between -10 and 10
        particles[i].vy = ((double)rand() / RAND_MAX) * 20 - 10; // Random velocity between -10 and 10
        particles[i].mass = ((double)rand() / RAND_MAX) * 5 + 1; // Random mass between 1 and 6
    }
}

void update_particle_positions(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;

        // Gravity effect
        particles[i].vy -= GRAVITATIONAL_CONSTANT * TIME_STEP;

        // Boundary collision detection and response
        if (particles[i].x < 0 || particles[i].x > BOX_SIZE) {
            particles[i].vx = -particles[i].vx; // Reflect velocity
            particles[i].x = fmax(0, fmin(particles[i].x, BOX_SIZE)); // Keep in bounds
        }
        if (particles[i].y < 0 || particles[i].y > BOX_SIZE) {
            particles[i].vy = -particles[i].vy; // Reflect velocity
            particles[i].y = fmax(0, fmin(particles[i].y, BOX_SIZE)); // Keep in bounds
        }
    }
}

void print_particle_states(Particle particles[], int num_particles, int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f), Mass %.2f\n", 
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
    printf("\n");
}

int main() {
    // Seed for randomness
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    initialize_particles(particles, NUM_PARTICLES);

    int total_steps = 100; // Total simulation steps
    for (int step = 0; step < total_steps; step++) {
        update_particle_positions(particles, NUM_PARTICLES);
        print_particle_states(particles, NUM_PARTICLES, step);
    }
    
    return 0;
}