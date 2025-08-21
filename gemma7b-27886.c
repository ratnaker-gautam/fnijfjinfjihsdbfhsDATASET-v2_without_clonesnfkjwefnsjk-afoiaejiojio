//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational Constant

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
    int numParticles = 100; // Number of particles
    Particle particles[numParticles]; // Array of particles

    // Initialize particles
    for (int i = 0; i < numParticles; i++) {
        particles[i].mass = 1.0; // Mass of each particle (in kg)
        particles[i].x = 0.0; // Initial position (in m)
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].vx = 0.0; // Initial velocity (in m/s)
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Calculate gravitational forces
    for (int i = 0; i < numParticles; i++) {
        for (int j = 0; j < numParticles; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particles[i].mass * particles[j].mass / distance * distance;

                particles[i].vx += force * dx / particles[i].mass;
                particles[i].vy += force * dy / particles[i].mass;
                particles[i].vz += force * dz / particles[i].mass;
            }
        }
    }

    // Simulate motion
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < numParticles; i++) {
            particles[i].x += particles[i].vx * t / 1000.0;
            particles[i].y += particles[i].vy * t / 1000.0;
            particles[i].z += particles[i].vz * t / 1000.0;
        }
    }

    // Print final positions
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}