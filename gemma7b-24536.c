//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store particle data
typedef struct Particle {
    double x;
    double y;
    double z;
    double mass;
    double charge;
} Particle;

// Define a function to calculate the force between two particles
double calculateForce(Particle *particle1, Particle *particle2) {
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double force = (particle1->charge * particle2->charge) / distance;

    return force;
}

// Main function
int main() {
    // Create an array of particles
    Particle particles[100];

    // Initialize the particles
    for (int i = 0; i < 100; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].mass = rand() % 10;
        particles[i].charge = rand() % 2 - 1;
    }

    // Calculate the force between each pair of particles
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            double force = calculateForce(&particles[i], &particles[j]);

            // Print the force
            printf("Force between particles %d and %d: %.2f\n", i, j, force);
        }
    }

    return 0;
}