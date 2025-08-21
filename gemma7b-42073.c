//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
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
        particles[i].mass = 1.0;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = rand() % 10;
        particles[i].vy = rand() % 10;
        particles[i].vz = rand() % 10;
    }

    // Calculate the force of gravity between each pair of particles
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (i != j) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particles[i].mass * particles[j].mass / distance;

                particles[i].vx += force * dx / particles[i].mass;
                particles[i].vy += force * dy / particles[i].mass;
                particles[i].vz += force * dz / particles[i].mass;
            }
        }
    }

    // Simulate the motion of the particles
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < 100; i++) {
            particles[i].x += particles[i].vx * t / 1000.0;
            particles[i].y += particles[i].vy * t / 1000.0;
            particles[i].z += particles[i].vz * t / 1000.0;
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < 100; i++) {
        printf("Particle %d: (x, y, z) = (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}