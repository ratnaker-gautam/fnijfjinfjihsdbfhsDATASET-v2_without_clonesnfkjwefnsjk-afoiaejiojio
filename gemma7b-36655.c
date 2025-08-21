//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a macro for pi
#define PI 3.14159

// Define a structure for a particle
typedef struct Particle {
    int mass;
    double x, y, z;
    double vx, vy, vz;
} Particle;

// Define a function to calculate the force between two particles
double calculateForce(Particle *particle1, Particle *particle2) {
    // Calculate the distance vector between the two particles
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;

    // Calculate the magnitude of the distance vector
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the two particles
    double force = (particle1->mass * particle2->mass) / distance;

    // Return the force
    return force;
}

int main() {
    // Create two particles
    Particle particle1;
    particle1.mass = 10;
    particle1.x = 0;
    particle1.y = 0;
    particle1.z = 0;
    particle1.vx = 0;
    particle1.vy = 0;
    particle1.vz = 0;

    Particle particle2;
    particle2.mass = 20;
    particle2.x = 5;
    particle2.y = 0;
    particle2.z = 0;
    particle2.vx = 0;
    particle2.vy = 0;
    particle2.vz = 0;

    // Calculate the force between the two particles
    double force = calculateForce(&particle1, &particle2);

    // Print the force
    printf("The force between the two particles is: %.2f", force);

    return 0;
}