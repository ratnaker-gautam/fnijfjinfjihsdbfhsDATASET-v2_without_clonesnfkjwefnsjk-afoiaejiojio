//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of particles in the simulation
#define NUM_PARTICLES 1000

// Define the initial position and velocity of each particle
#define INIT_POSITION 200
#define INIT_VELOCITY 10

// Define the maximum velocity and acceleration of each particle
#define MAX_VELOCITY 50
#define MAX_ACCELERATION 5

struct particle {
    int id;
    double position;
    double velocity;
    double acceleration;
};

void initialize_particles(struct particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].id = i;
        particles[i].position = INIT_POSITION;
        particles[i].velocity = INIT_VELOCITY;
        particles[i].acceleration = 0;
    }
}

void update_particles(struct particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].position += particles[i].velocity * dt;
        particles[i].velocity += particles[i].acceleration * dt;
        if (particles[i].velocity > MAX_VELOCITY) {
            particles[i].velocity = MAX_VELOCITY;
        }
        if (particles[i].velocity < 0) {
            particles[i].velocity = 0;
        }
    }
}

void print_particles(struct particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: position = %lf, velocity = %lf\n", particles[i].id, particles[i].position, particles[i].velocity);
    }
}

int main() {
    // Initialize the particles
    struct particle particles[NUM_PARTICLES];
    initialize_particles(particles);

    // Simulate the particle motion
    double dt = 0.01;
    int num_steps = 1000;
    for (int i = 0; i < num_steps; i++) {
        update_particles(particles, dt);
    }

    // Print the final positions of the particles
    printf("Final positions:\n");
    print_particles(particles);

    return 0;
}