//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define EARTH_MASS 5.972e24

// Define the radius of the Earth.
#define EARTH_RADIUS 6.371e6

// Define the number of particles.
#define NUM_PARTICLES 1000

// Define the timestep.
#define DT 0.01

// Define the maximum number of iterations.
#define MAX_ITERATIONS 10000

// Define the structure of a particle.
typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} particle;

// Create an array of particles.
particle particles[NUM_PARTICLES];

// Initialize the particles.
void initialize_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        // Generate a random position for the particle.
        particles[i].x = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].y = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].z = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;

        // Generate a random velocity for the particle.
        particles[i].vx = (rand() / (RAND_MAX + 1.0)) * 200 - 100;
        particles[i].vy = (rand() / (RAND_MAX + 1.0)) * 200 - 100;
        particles[i].vz = (rand() / (RAND_MAX + 1.0)) * 200 - 100;

        // Generate a random mass for the particle.
        particles[i].m = (rand() / (RAND_MAX + 1.0)) * 1000;
    }
}

// Update the particles' positions and velocities.
void update_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        // Calculate the gravitational force on the particle.
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i == j) {
                continue;
            }

            // Calculate the distance between the particles.
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force between the particles.
            double f = G * particles[i].m * particles[j].m / (r * r);

            // Calculate the direction of the gravitational force.
            double ux = dx / r;
            double uy = dy / r;
            double uz = dz / r;

            // Add the gravitational force to the particle.
            fx += f * ux;
            fy += f * uy;
            fz += f * uz;
        }

        // Update the particle's velocity.
        particles[i].vx += fx * DT / particles[i].m;
        particles[i].vy += fy * DT / particles[i].m;
        particles[i].vz += fz * DT / particles[i].m;

        // Update the particle's position.
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the particles.
    initialize_particles();

    // Update the particles' positions and velocities.
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        update_particles();
    }

    // Print the final positions of the particles.
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}