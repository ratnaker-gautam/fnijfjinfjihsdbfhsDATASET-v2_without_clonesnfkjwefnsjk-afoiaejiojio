//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // acceleration due to gravity in m/s^2
#define PI 3.14159265358979323846
#define TIME_STEP 0.01 // time step for simulation
#define TOTAL_TIMESTEPS 1000 // number of time steps to simulate
#define MAX_PARTICLES 10 // maximum number of particles in simulation

typedef struct {
    float x, y; // position coordinates
    float vx, vy; // velocity components
    float mass; // mass of the particle
} Particle;

void initialize_particles(Particle *particles, int count) {
    for (int i = 0; i < count; i++) {
        particles[i].x = rand() % 100; // random initial x position
        particles[i].y = rand() % 100; // random initial y position
        particles[i].vx = (rand() % 20 - 10) / 10.0; // random initial velocity x
        particles[i].vy = (rand() % 20 - 10) / 10.0; // random initial velocity y
        particles[i].mass = (rand() % 50 + 1); // random mass
    }
}

void update_particles(Particle *particles, int count, float dt) {
    for (int i = 0; i < count; i++) {
        particles[i].vy -= G * dt; // apply gravity
        particles[i].x += particles[i].vx * dt; // update x position
        particles[i].y += particles[i].vy * dt; // update y position
        
        // Check for ground collision
        if (particles[i].y < 0) {
            particles[i].y = 0; // reset position to ground level
            particles[i].vy *= -0.5; // reverse velocity (bounce effect)
        }
        
        // Reset positions if they move out of bounds
        if (particles[i].x < 0 || particles[i].x > 100) {
            particles[i].x = rand() % 100; // reset x position
            particles[i].vx = (rand() % 20 - 10) / 10.0; // reset x velocity
        }
        if (particles[i].y < 0 || particles[i].y > 100) {
            particles[i].y = 0; // reset y position
            particles[i].vy *= -0.5; // reverse velocity (bounce effect)
        }
    }
}

void print_particles(const Particle *particles, int count) {
    printf("\nParticles:\n");
    for (int i = 0; i < count; i++) {
        printf("Particle %d: X: %.2f, Y: %.2f, Vx: %.2f, Vy: %.2f, Mass: %.2f\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
}

int main() {
    srand(time(NULL)); // seed for random number generation
    Particle particles[MAX_PARTICLES];
    int particle_count = 5; // number of particles to simulate
    
    initialize_particles(particles, particle_count);
    
    // Simulation loop
    for (int step = 0; step < TOTAL_TIMESTEPS; step++) {
        update_particles(particles, particle_count, TIME_STEP);
        print_particles(particles, particle_count);
        
        // Sleep to slow down the output (for visibility)
        struct timespec req = {0, 100000000}; // 0.1 seconds
        nanosleep(&req, NULL);
    }
    
    return 0; // successful execution
}