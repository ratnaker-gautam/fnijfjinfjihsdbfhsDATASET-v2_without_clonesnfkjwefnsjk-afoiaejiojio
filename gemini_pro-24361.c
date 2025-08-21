//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 1

// Define the number of particles
#define N 100

// Define the particle struct
typedef struct particle {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} particle;

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
    for (int i = 0; i < N; i++) {
        // Randomly generate the particle's position
        particles[i].x = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].y = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].z = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;

        // Randomly generate the particle's velocity
        particles[i].vx = (rand() / (double)RAND_MAX) * 200 - 100;
        particles[i].vy = (rand() / (double)RAND_MAX) * 200 - 100;
        particles[i].vz = (rand() / (double)RAND_MAX) * 200 - 100;

        // Set the particle's mass
        particles[i].m = 1e3;
    }
}

// Update the particles' positions and velocities
void update_particles() {
    for (int i = 0; i < N; i++) {
        // Update the particle's position
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;

        // Calculate the gravitational force on the particle
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) {
                continue;
            }

            // Calculate the distance between the particles
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force
            double f = G * particles[i].m * particles[j].m / (r * r);

            // Add the gravitational force to the particle's acceleration
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }

        // Update the particle's velocity
        particles[i].vx += fx * DT;
        particles[i].vy += fy * DT;
        particles[i].vz += fz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    initialize_particles();

    // Run the simulation
    for (int i = 0; i < 1000; i++) {
        // Update the particles' positions and velocities
        update_particles();

        // Print the particles' positions
        for (int j = 0; j < N; j++) {
            printf("%f %f %f\n", particles[j].x, particles[j].y, particles[j].z);
        }

        printf("\n");
    }

    return 0;
}