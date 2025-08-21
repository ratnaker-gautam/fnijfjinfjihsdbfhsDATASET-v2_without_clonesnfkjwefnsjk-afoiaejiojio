//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

int main() {
    // Initialize the particles
    int n = 100;
    Particle particles[100];
    for (int i = 0; i < n; i++) {
        particles[i].mass = 1000;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }

    // Simulate the gravity
    double dt = 0.001;
    for (int t = 0; t < 10000; t++) {
        // Calculate the forces
        for (int i = 0; i < n; i++) {
            for (int j = i+1; j < n; j++) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * particles[i].mass * particles[j].mass / (r*r);
                particles[i].vx += f * dx / r * dt;
                particles[i].vy += f * dy / r * dt;
                particles[i].vz += f * dz / r * dt;
                particles[j].vx -= f * dx / r * dt;
                particles[j].vy -= f * dy / r * dt;
                particles[j].vz -= f * dz / r * dt;
            }
        }

        // Update the positions
        for (int i = 0; i < n; i++) {
            particles[i].x += particles[i].vx * dt;
            particles[i].y += particles[i].vy * dt;
            particles[i].z += particles[i].vz * dt;
        }
    }

    // Print the final positions
    for (int i = 0; i < n; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}