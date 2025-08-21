//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: modular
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
#define DT 0.01

// Define the number of particles
#define N 100

// Define the particle structure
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
void init_particles() {
    for (int i = 0; i < N; i++) {
        particles[i].x = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].y = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].z = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].vx = (rand() / (RAND_MAX + 1.0)) * 200 - 100;
        particles[i].vy = (rand() / (RAND_MAX + 1.0)) * 200 - 100;
        particles[i].vz = (rand() / (RAND_MAX + 1.0)) * 200 - 100;
        particles[i].m = (rand() / (RAND_MAX + 1.0)) * 1000;
    }
}

// Calculate the force between two particles
void calculate_force(particle *p1, particle *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = (G * p1->m * p2->m) / (r * r);
    p1->vx += f * dx / p1->m * DT;
    p1->vy += f * dy / p1->m * DT;
    p1->vz += f * dz / p1->m * DT;
    p2->vx -= f * dx / p2->m * DT;
    p2->vy -= f * dy / p2->m * DT;
    p2->vz -= f * dz / p2->m * DT;
}

// Update the positions of the particles
void update_positions() {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    init_particles();

    // Loop over the time steps
    for (int t = 0; t < 1000; t++) {
        // Calculate the force between each pair of particles
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                calculate_force(&particles[i], &particles[j]);
            }
        }

        // Update the positions of the particles
        update_positions();
    }

    // Print the final positions of the particles
    for (int i = 0; i < N; i++) {
        printf("Particle %d: x = %.2f, y = %.2f, z = %.2f\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}