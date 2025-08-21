//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11 // N m^2 / kg^2

// Define the mass of the Earth
#define M_EARTH 5.972e24 // kg

// Define the radius of the Earth
#define R_EARTH 6.371e6 // m

// Define the time step
#define DT 10 // s

// Define the number of particles
#define N 100

// Define the particle struct
typedef struct {
    double m; // mass (kg)
    double x; // position (m)
    double y; // position (m)
    double z; // position (m)
    double vx; // velocity (m/s)
    double vy; // velocity (m/s)
    double vz; // velocity (m/s)
} particle;

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
    for (int i = 0; i < N; i++) {
        // Set the mass of the particle
        particles[i].m = 1000; // kg

        // Set the position of the particle
        particles[i].x = (rand() % (int)(2 * R_EARTH)) - R_EARTH; // m
        particles[i].y = (rand() % (int)(2 * R_EARTH)) - R_EARTH; // m
        particles[i].z = (rand() % (int)(2 * R_EARTH)) - R_EARTH; // m

        // Set the velocity of the particle
        particles[i].vx = (rand() % 1000) - 500; // m/s
        particles[i].vy = (rand() % 1000) - 500; // m/s
        particles[i].vz = (rand() % 1000) - 500; // m/s
    }
}

// Calculate the gravitational force between two particles
void calculate_force(particle *p1, particle *p2) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f = G * p1->m * p2->m / (r * r);

    // Calculate the unit vector in the direction of the force
    double ux = dx / r;
    double uy = dy / r;
    double uz = dz / r;

    // Apply the force to the particles
    p1->vx += f * ux * DT / p1->m;
    p1->vy += f * uy * DT / p1->m;
    p1->vz += f * uz * DT / p1->m;
    p2->vx -= f * ux * DT / p2->m;
    p2->vy -= f * uy * DT / p2->m;
    p2->vz -= f * uz * DT / p2->m;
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
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational force between each pair of particles
        for (int j = 0; j < N; j++) {
            for (int k = j + 1; k < N; k++) {
                calculate_force(&particles[j], &particles[k]);
            }
        }

        // Update the positions of the particles
        update_positions();
    }

    // Print the final positions of the particles
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}