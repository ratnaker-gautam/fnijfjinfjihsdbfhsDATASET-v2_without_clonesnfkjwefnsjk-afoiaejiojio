//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: dynamic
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
    // Create an array of particles
    Particle particles[] = {
        {1.0e-3, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0},
        {2.0e-3, 1.0, 0.0, 0.0, 0.0, 1.0, 0.0},
        {3.0e-3, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0}
    };

    // Calculate the force between each pair of particles
    for (int i = 0; i < 3; i++) {
        for (int j = i; j < 3; j++) {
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

    // Update the positions and velocities of the particles
    for (int i = 0; i < 3; i++) {
        particles[i].x += particles[i].vx * 0.01;
        particles[i].y += particles[i].vy * 0.01;
        particles[i].z += particles[i].vz * 0.01;
    }

    // Print the positions of the particles
    for (int i = 0; i < 3; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i + 1, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}