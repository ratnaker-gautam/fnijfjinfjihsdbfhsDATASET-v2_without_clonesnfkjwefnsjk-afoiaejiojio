//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

int main() {
    // Create an array of particles
    Particle particles[100];

    // Initialize the particles
    for (int i = 0; i < 100; i++) {
        particles[i].mass = rand() % 1000;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = rand() % 1000;
        particles[i].vy = rand() % 1000;
        particles[i].vz = rand() % 1000;
    }

    // Simulate the particles
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < 100; i++) {
            // Calculate the acceleration of each particle
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;
            for (int j = 0; j < 100; j++) {
                if (i != j) {
                    double dx = particles[i].x - particles[j].x;
                    double dy = particles[i].y - particles[j].y;
                    double dz = particles[i].z - particles[j].z;
                    double distance = sqrt(dx * dx + dy * dy + dz * dz);
                    ax += G * particles[j].mass / distance * dx / distance;
                    ay += G * particles[j].mass / distance * dy / distance;
                    az += G * particles[j].mass / distance * dz / distance;
                }
            }

            // Update the particle's velocity and position
            particles[i].vx += ax * 0.1;
            particles[i].vy += ay * 0.1;
            particles[i].vz += az * 0.1;
            particles[i].x += particles[i].vx * 0.1;
            particles[i].y += particles[i].vy * 0.1;
            particles[i].z += particles[i].vz * 0.1;
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < 100; i++) {
        printf("Particle %d: (x, y, z) = (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}