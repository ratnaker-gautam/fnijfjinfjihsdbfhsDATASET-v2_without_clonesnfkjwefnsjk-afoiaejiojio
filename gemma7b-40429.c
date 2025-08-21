//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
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
    int n_particles = 100;
    Particle particles[n_particles];

    // Initialize particles
    for (int i = 0; i < n_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = rand() % 10;
        particles[i].vy = rand() % 10;
        particles[i].vz = rand() % 10;
    }

    // Calculate forces between particles
    for (int i = 0; i < n_particles; i++) {
        for (int j = 0; j < n_particles; j++) {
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

    // Update particle positions and velocities
    for (int i = 0; i < n_particles; i++) {
        particles[i].x += particles[i].vx * 0.01;
        particles[i].y += particles[i].vy * 0.01;
        particles[i].z += particles[i].vz * 0.01;
    }

    // Print particle positions
    for (int i = 0; i < n_particles; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}