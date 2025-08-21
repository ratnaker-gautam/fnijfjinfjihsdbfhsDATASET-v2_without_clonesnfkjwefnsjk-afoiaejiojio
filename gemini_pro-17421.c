//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 1

// Define the number of particles
#define N 1000

// Define the particle struct
typedef struct {
    double x, y, z; // Position
    double vx, vy, vz; // Velocity
    double m; // Mass
} Particle;

// Create an array of particles
Particle particles[N];

// Initialize the particles
void initialize_particles() {
    for (int i = 0; i < N; i++) {
        // Set the position of the particle
        particles[i].x = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
        particles[i].y = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
        particles[i].z = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;

        // Set the velocity of the particle
        particles[i].vx = (rand() / (double)RAND_MAX - 0.5) * 100;
        particles[i].vy = (rand() / (double)RAND_MAX - 0.5) * 100;
        particles[i].vz = (rand() / (double)RAND_MAX - 0.5) * 100;

        // Set the mass of the particle
        particles[i].m = 1e3;
    }
}

// Calculate the gravitational force between two particles
void calculate_force(Particle *p1, Particle *p2) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f = G * p1->m * p2->m / (r * r);

    // Apply the force to the particles
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p1->vz += f * dz / r;

    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
    p2->vz -= f * dz / r;
}

// Update the positions of the particles
void update_positions() {
    for (int i = 0; i < N; i++) {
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

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Calculate the forces between the particles
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                calculate_force(&particles[i], &particles[j]);
            }
        }

        // Update the positions of the particles
        update_positions();
    }

    // Print the positions of the particles
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}