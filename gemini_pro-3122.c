//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: intelligent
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
#define DT 100

// Define the number of particles
#define N 1000

// Define the particle structure
typedef struct {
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
        // Randomly generate the position of the particle
        particles[i].x = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].y = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].z = (double)rand() / (double)RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;

        // Randomly generate the velocity of the particle
        particles[i].vx = (double)rand() / (double)RAND_MAX * 200 - 100;
        particles[i].vy = (double)rand() / (double)RAND_MAX * 200 - 100;
        particles[i].vz = (double)rand() / (double)RAND_MAX * 200 - 100;

        // Randomly generate the mass of the particle
        particles[i].m = (double)rand() / (double)RAND_MAX * 1000 + 1;
    }
}

// Update the positions and velocities of the particles
void update_particles() {
    for (int i = 0; i < N; i++) {
        // Calculate the acceleration of the particle due to gravity
        double ax = 0;
        double ay = 0;
        double az = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) {
                continue;
            }

            // Calculate the distance between the two particles
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the force between the two particles
            double f = G * particles[i].m * particles[j].m / (r * r);

            // Calculate the acceleration of the particle due to the force
            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }

        // Update the velocity of the particle
        particles[i].vx += ax * DT;
        particles[i].vy += ay * DT;
        particles[i].vz += az * DT;

        // Update the position of the particle
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    initialize_particles();

    // Update the particles
    for (int i = 0; i < 10000; i++) {
        update_particles();
    }

    // Print the positions of the particles
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}