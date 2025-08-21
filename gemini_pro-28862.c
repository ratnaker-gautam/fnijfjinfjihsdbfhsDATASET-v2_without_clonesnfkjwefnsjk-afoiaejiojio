//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Particle system data structure
typedef struct Particle {
    double x, y, z;       // Position
    double vx, vy, vz;    // Velocity
    double m;            // Mass
} Particle;

// Simulation parameters
const int NPARTICLES = 1000;    // Number of particles
const double G = 6.674e-11;    // Gravitational constant
const double DT = 1e-3;         // Time step

// Initialize particle system
void initParticles(Particle *particles) {
    for (int i = 0; i < NPARTICLES; i++) {
        // Randomize position
        particles[i].x = (rand() / (double)RAND_MAX) * 100;
        particles[i].y = (rand() / (double)RAND_MAX) * 100;
        particles[i].z = (rand() / (double)RAND_MAX) * 100;

        // Randomize velocity
        particles[i].vx = (rand() / (double)RAND_MAX) * 10;
        particles[i].vy = (rand() / (double)RAND_MAX) * 10;
        particles[i].vz = (rand() / (double)RAND_MAX) * 10;

        // Set mass
        particles[i].m = 1;
    }
}

// Calculate gravitational force between two particles
void calculateForce(Particle *p1, Particle *p2, double *fx, double *fy, double *fz) {
    // Calculate distance between particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate force
    *fx = G * p1->m * p2->m * dx / (r * r * r);
    *fy = G * p1->m * p2->m * dy / (r * r * r);
    *fz = G * p1->m * p2->m * dz / (r * r * r);
}

// Update particle positions and velocities
void updateParticles(Particle *particles) {
    for (int i = 0; i < NPARTICLES; i++) {
        // Calculate total force on particle
        double fx = 0, fy = 0, fz = 0;
        for (int j = 0; j < NPARTICLES; j++) {
            if (i != j) {
                calculateForce(&particles[i], &particles[j], &fx, &fy, &fz);
            }
        }

        // Update particle's position
        particles[i].x += particles[i].vx * DT + 0.5 * fx * DT * DT;
        particles[i].y += particles[i].vy * DT + 0.5 * fy * DT * DT;
        particles[i].z += particles[i].vz * DT + 0.5 * fz * DT * DT;

        // Update particle's velocity
        particles[i].vx += fx * DT;
        particles[i].vy += fy * DT;
        particles[i].vz += fz * DT;
    }
}

// Main simulation loop
int main() {
    // Initialize particle system
    Particle particles[NPARTICLES];
    initParticles(particles);

    // Run simulation for 1000 time steps
    for (int t = 0; t < 1000; t++) {
        // Update particle positions and velocities
        updateParticles(particles);

        // Print particle positions
        printf("Time step %d:\n", t);
        for (int i = 0; i < NPARTICLES; i++) {
            printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].z);
        }
    }

    return 0;
}