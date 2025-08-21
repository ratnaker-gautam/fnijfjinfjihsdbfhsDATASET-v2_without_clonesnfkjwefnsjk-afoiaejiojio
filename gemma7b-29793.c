//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store particle data
typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

// Define a function to calculate the force between two particles
double calculateForce(Particle *particle1, Particle *particle2) {
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double force = (particle1->mass * particle2->mass) / distance;

    return force;
}

int main() {
    // Create an array of particles
    Particle particles[10];

    // Initialize the particles
    for (int i = 0; i < 10; i++) {
        particles[i].mass = 1.0;
        particles[i].x = i;
        particles[i].y = i;
        particles[i].z = i;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Calculate the force between each pair of particles
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            double force = calculateForce(&particles[i], &particles[j]);

            // Print the force
            printf("Force between particles %d and %d: %.2f\n", i, j, force);
        }
    }

    return 0;
}