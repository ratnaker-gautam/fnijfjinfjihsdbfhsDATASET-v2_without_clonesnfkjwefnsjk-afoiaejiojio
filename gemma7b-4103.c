//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535

typedef struct Particle {
    double mass;
    double charge;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

void main() {
    int nParticles = 100;
    Particle particles[nParticles];

    // Initialize particle properties
    for (int i = 0; i < nParticles; i++) {
        particles[i].mass = 0.1 * i;
        particles[i].charge = i % 2 == 0 ? 1 : -1;
        particles[i].x = (i + 1) * 2;
        particles[i].y = (i + 1) * 2;
        particles[i].z = 0;
        particles[i].vx = 0.05 * i;
        particles[i].vy = 0.05 * i;
        particles[i].vz = 0;
    }

    // Simulate particle motion
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < nParticles; i++) {
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;

            // Calculate forces on particle
            for (int j = 0; j < nParticles; j++) {
                if (i != j) {
                    double dx = particles[i].x - particles[j].x;
                    double dy = particles[i].y - particles[j].y;
                    double dz = particles[i].z - particles[j].z;

                    double distance = sqrt(dx * dx + dy * dy + dz * dz);

                    double force = 1.0 / distance;

                    ax += force * dx / particles[i].mass;
                    ay += force * dy / particles[i].mass;
                    az += force * dz / particles[i].mass;
                }
            }

            // Update particle velocity and position
            particles[i].vx += ax * 0.01;
            particles[i].vy += ay * 0.01;
            particles[i].vz += az * 0.01;

            particles[i].x += particles[i].vx * 0.01;
            particles[i].y += particles[i].vy * 0.01;
            particles[i].z += particles[i].vz * 0.01;
        }
    }

    // Print final positions of particles
    for (int i = 0; i < nParticles; i++) {
        printf("Particle %d: (x, y, z) = (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}