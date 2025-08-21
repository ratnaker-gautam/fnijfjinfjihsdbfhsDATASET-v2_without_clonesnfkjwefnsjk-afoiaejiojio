//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: expert-level
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 9.81 // acceleration due to gravity (m/s^2)
#define NUM_PARTICLES 100 // number of particles
#define TIME_STEP 0.01 // time step for simulation (s)
#define MAX_TIME 10.0 // maximum simulation time (s)

typedef struct {
    double mass; // mass of the particle (kg)
    double pos[3]; // position of the particle (x, y, z) in meters
    double vel[3]; // velocity of the particle (vx, vy, vz) in m/s
} Particle;

void initialize_particles(Particle particles[], int num) {
    for(int i = 0; i < num; i++) {
        particles[i].mass = 1.0 + (rand() % 10) / 10.0; // random mass between 1 and 2 kg
        particles[i].pos[0] = ((double)(rand() % 200) - 100) / 10.0; // x position in range [-10, 10]
        particles[i].pos[1] = ((double)(rand() % 200) - 100) / 10.0; // y position in range [-10, 10]
        particles[i].pos[2] = ((double)(rand() % 200) - 100) / 10.0; // z position in range [-10, 10]
        particles[i].vel[0] = ((double)(rand() % 200) - 100) / 100.0; // random initial velocity
        particles[i].vel[1] = ((double)(rand() % 200) - 100) / 100.0;
        particles[i].vel[2] = ((double)(rand() % 200) - 100) / 100.0;
    }
}

void update_particle(Particle *particle) {
    // Update position based on velocity
    particle->pos[0] += particle->vel[0] * TIME_STEP;
    particle->pos[1] += particle->vel[1] * TIME_STEP;
    particle->pos[2] += particle->vel[2] * TIME_STEP; 

    // Apply gravitational force
    particle->vel[1] -= G * TIME_STEP; // only in the y direction for simplicity
}

void display_particles(Particle particles[], int num, double time) {
    printf("Time: %.2f seconds\n", time);
    printf("Particles State:\n");
    for(int i = 0; i < num; i++) {
        printf("Particle %d: Position (%.2f, %.2f, %.2f), Velocity (%.2f, %.2f, %.2f)\n",
               i, particles[i].pos[0], particles[i].pos[1], particles[i].pos[2],
               particles[i].vel[0], particles[i].vel[1], particles[i].vel[2]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Particle particles[NUM_PARTICLES]; // Create an array of particles
    initialize_particles(particles, NUM_PARTICLES); // Initialize particles

    double time = 0.0; // Initialize time

    // Simulation loop
    while(time < MAX_TIME) {
        for(int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]); // Update each particle
        }
        display_particles(particles, NUM_PARTICLES, time); // Display particles
        time += TIME_STEP; // Increment time
        usleep(100000); // Sleep for 100 milliseconds to slow down the output for visibility
    }

    return 0;
}