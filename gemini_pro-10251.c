//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double radius;
    double x, y, z;
    double vx, vy, vz;
} Particle;

int main() {
    // Create a system of particles
    const int num_particles = 1000;
    Particle particles[num_particles];
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].radius = 0.1;
        particles[i].x = (rand() / (double)RAND_MAX) * 100.0;
        particles[i].y = (rand() / (double)RAND_MAX) * 100.0;
        particles[i].z = (rand() / (double)RAND_MAX) * 100.0;
        particles[i].vx = (rand() / (double)RAND_MAX) * 2.0;
        particles[i].vy = (rand() / (double)RAND_MAX) * 2.0;
        particles[i].vz = (rand() / (double)RAND_MAX) * 2.0;
    }

    // Set up the simulation parameters
    const double dt = 0.01; // Time step
    const double G = 6.674e-11; // Gravitational constant
    const double softening = 0.1; // Softening parameter

    // Run the simulation
    for (int t = 0; t < 10000; t++) {
        // Calculate the forces on each particle
        for (int i = 0; i < num_particles; i++) {
            particles[i].vx = 0.0;
            particles[i].vy = 0.0;
            particles[i].vz = 0.0;
            for (int j = 0; j < num_particles; j++) {
                if (i != j) {
                    double dx = particles[i].x - particles[j].x;
                    double dy = particles[i].y - particles[j].y;
                    double dz = particles[i].z - particles[j].z;
                    double r2 = dx * dx + dy * dy + dz * dz + softening * softening;
                    double r3 = r2 * sqrt(r2);
                    particles[i].vx += G * particles[j].mass * dx / r3;
                    particles[i].vy += G * particles[j].mass * dy / r3;
                    particles[i].vz += G * particles[j].mass * dz / r3;
                }
            }
        }

        // Update the positions and velocities of the particles
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx * dt;
            particles[i].y += particles[i].vy * dt;
            particles[i].z += particles[i].vz * dt;
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}