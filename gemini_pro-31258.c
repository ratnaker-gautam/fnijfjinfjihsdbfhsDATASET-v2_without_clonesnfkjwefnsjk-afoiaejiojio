//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: careful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1.0

// Define the number of particles
#define N 100

// Define the array of particles
struct particle {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
};

struct particle particles[N];

// Initialize the particles
void initialize_particles() {
    for (int i = 0; i < N; i++) {
        particles[i].x = (double)rand() / (double)RAND_MAX * R_EARTH;
        particles[i].y = (double)rand() / (double)RAND_MAX * R_EARTH;
        particles[i].z = (double)rand() / (double)RAND_MAX * R_EARTH;
        particles[i].vx = (double)rand() / (double)RAND_MAX * 1000.0;
        particles[i].vy = (double)rand() / (double)RAND_MAX * 1000.0;
        particles[i].vz = (double)rand() / (double)RAND_MAX * 1000.0;
        particles[i].m = (double)rand() / (double)RAND_MAX * 1000.0;
    }
}

// Calculate the force between two particles
void calculate_force(struct particle *p1, struct particle *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * p1->m * p2->m / (r * r);
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p1->vz += f * dz / r;
}

// Update the positions and velocities of the particles
void update_particles() {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            calculate_force(&particles[i], &particles[j]);
        }
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    initialize_particles();

    // Update the particles for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        update_particles();
    }

    // Print the final positions of the particles
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}