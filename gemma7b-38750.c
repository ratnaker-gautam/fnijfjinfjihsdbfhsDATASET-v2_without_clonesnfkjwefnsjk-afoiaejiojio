//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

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
    // Define an array of particles
    Particle particles[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {2.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {3.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0},
        {4.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0}
    };

    // Calculate the gravitational force between each pair of particles
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;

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
        for (int i = 0; i < 4; i++) {
            particles[i].x += particles[i].vx * t / 1000.0;
            particles[i].y += particles[i].vy * t / 1000.0;
            particles[i].z += particles[i].vz * t / 1000.0;
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < 4; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i + 1, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}