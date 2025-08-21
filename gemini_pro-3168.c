//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass and gravity
#define MASS 1.0
#define GRAVITY 9.81

// Define the time step
#define DT 0.01

// Define the number of particles
#define N 1000

// Define the particle structure
typedef struct {
    double x, y, z;    // Position
    double vx, vy, vz; // Velocity
    double fx, fy, fz; // Force
} Particle;

// Initialize the particles
void init_particles(Particle *p) {
    for (int i = 0; i < N; i++) {
        p[i].x = drand48() * 100.0;
        p[i].y = drand48() * 100.0;
        p[i].z = drand48() * 100.0;
        p[i].vx = 0.0;
        p[i].vy = 0.0;
        p[i].vz = 0.0;
        p[i].fx = 0.0;
        p[i].fy = -MASS * GRAVITY;
        p[i].fz = 0.0;
    }
}

// Update the forces and positions of the particles
void update_particles(Particle *p) {
    for (int i = 0; i < N; i++) {
        // Calculate the force on the particle
        p[i].fx = 0.0;
        p[i].fy = -MASS * GRAVITY;
        p[i].fz = 0.0;

        // Update the position of the particle
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
        p[i].z += p[i].vz * DT;

        // Update the velocity of the particle
        p[i].vx += p[i].fx * DT / MASS;
        p[i].vy += p[i].fy * DT / MASS;
        p[i].vz += p[i].fz * DT / MASS;
    }
}

// Main function
int main() {
    // Initialize the particles
    Particle p[N];
    init_particles(p);

    // Update the particles for a number of time steps
    for (int i = 0; i < 10000; i++) {
        update_particles(p);
    }

    // Print the final positions of the particles
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }

    return 0;
}