//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1

// Define the number of particles
#define N 1000

// Define the particle data structure
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double m;
} particle;

// Initialize the particles
void init_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Generate a random position within a sphere of radius R_EARTH
        p[i].x = (2 * R_EARTH * ((double)rand() / (RAND_MAX + 1.0))) - R_EARTH;
        p[i].y = (2 * R_EARTH * ((double)rand() / (RAND_MAX + 1.0))) - R_EARTH;
        p[i].z = (2 * R_EARTH * ((double)rand() / (RAND_MAX + 1.0))) - R_EARTH;

        // Generate a random velocity
        p[i].vx = 2 * ((double)rand() / (RAND_MAX + 1.0)) - 1;
        p[i].vy = 2 * ((double)rand() / (RAND_MAX + 1.0)) - 1;
        p[i].vz = 2 * ((double)rand() / (RAND_MAX + 1.0)) - 1;

        // Assign a random mass
        p[i].m = 1e3;
    }
}

// Update the positions and velocities of the particles
void update_particles(particle *p) {
    // Calculate the gravitational force on each particle
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            // Calculate the distance between the particles
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force
            double f = G * p[i].m * p[j].m / (r * r);

            // Calculate the acceleration on each particle
            p[i].vx += f * dx / r * DT;
            p[i].vy += f * dy / r * DT;
            p[i].vz += f * dz / r * DT;
            p[j].vx -= f * dx / r * DT;
            p[j].vy -= f * dy / r * DT;
            p[j].vz -= f * dz / r * DT;
        }
    }

    // Update the positions and velocities of the particles
    for (int i = 0; i < N; i++) {
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
        p[i].z += p[i].vz * DT;
    }
}

// Print the positions of the particles
void print_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }
}

int main() {
    // Initialize the particles
    particle p[N];
    init_particles(p);

    // Update the positions and velocities of the particles
    for (int i = 0; i < 1000; i++) {
        update_particles(p);
    }

    // Print the positions of the particles
    print_particles(p);

    return 0;
}