//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time step (seconds)
#define NUM_PARTICLES 3 // Number of particles in the simulation
#define MAX_TIME 10.0 // Maximum simulation time (seconds)

typedef struct {
    double mass; // Mass of the particle (kg)
    double position[2]; // Position (x, y) coordinates (m)
    double velocity[2]; // Velocity (vx, vy) (m/s)
} Particle;

void initialize_particle(Particle *particle, double mass, double x, double y, double vx, double vy) {
    particle->mass = mass;
    particle->position[0] = x;
    particle->position[1] = y;
    particle->velocity[0] = vx;
    particle->velocity[1] = vy;
}

void update_particle(Particle *particle) {
    // Update velocity by applying gravitational force
    particle->velocity[1] -= G * DT; // Update vertical velocity (y-axis)

    // Update position based on velocity
    particle->position[0] += particle->velocity[0] * DT; // Update x position
    particle->position[1] += particle->velocity[1] * DT; // Update y position

    // Check for ground collision
    if (particle->position[1] < 0) {
        particle->position[1] = 0; // Reset position to ground level
        particle->velocity[1] *= -0.8; // Reflect velocity and apply damping
    }
}

void print_particle_state(const Particle *particle, double time) {
    printf("Time: %.2f s | Position: (%.2f, %.2f) m | Velocity: (%.2f, %.2f) m/s\n",
           time, particle->position[0], particle->position[1],
           particle->velocity[0], particle->velocity[1]);
}

void simulate(Particle *particles, double total_time) {
    double current_time = 0.0;

    while (current_time <= total_time) {
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
            print_particle_state(&particles[i], current_time);
        }
        current_time += DT; // Increment time
        printf("\n"); // New line for better readability
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Particle particles[NUM_PARTICLES];

    // Initialize particles with random values
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double mass = ((rand() % 10) + 1); // Mass between 1kg and 10kg
        double x = (rand() % 20) + 5; // Initial x position (5m to 25m)
        double y = (rand() % 20) + 5; // Initial y position (5m to 25m)
        double vx = (rand() % 20) - 10; // Initial x velocity (-10m/s to 10m/s)
        double vy = (rand() % 20) - 10; // Initial y velocity (-10m/s to 10m/s)

        initialize_particle(&particles[i], mass, x, y, vx, vy);
    }

    // Start simulation
    simulate(particles, MAX_TIME);

    return 0;
}