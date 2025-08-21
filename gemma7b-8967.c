//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: authentic
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} particle_t;

int main() {
    particle_t particles[100];
    int i;

    // Initialize particles
    for (i = 0; i < 100; i++) {
        particles[i].mass = rand() % 1000;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
    }

    // Calculate forces
    for (i = 0; i < 100; i++) {
        double force_x = 0;
        double force_y = 0;
        double force_z = 0;

        // Calculate force from other particles
        for (int j = 0; j < 100; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particles[j].mass * particles[i].mass / distance * distance;

                force_x += force * dx / distance;
                force_y += force * dy / distance;
                force_z += force * dz / distance;
            }
        }

        // Update particle's acceleration
        particles[i].x += force_x * 0.01;
        particles[i].y += force_y * 0.01;
        particles[i].z += force_z * 0.01;
    }

    // Print results
    for (i = 0; i < 100; i++) {
        printf("Particle %d: mass = %.2lf, position = (%.2lf, %.2lf, %.2lf), acceleration = (%.2lf, %.2lf, %.2lf)\n", i, particles[i].mass, particles[i].x, particles[i].y, particles[i].z, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}