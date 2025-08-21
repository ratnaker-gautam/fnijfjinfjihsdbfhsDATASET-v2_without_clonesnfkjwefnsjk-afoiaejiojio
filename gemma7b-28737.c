//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double ax;
    double ay;
    double az;
} Particle;

void calculate_forces(Particle *particle) {
    // Calculate the acceleration of each particle due to gravity
    particle->ax = G * particle->mass * (particle->x / (particle->mass * particle->x * particle->x + particle->y * particle->y + particle->z * particle->z)) * particle->x;
    particle->ay = G * particle->mass * (particle->y / (particle->mass * particle->x * particle->x + particle->y * particle->y + particle->z * particle->z)) * particle->y;
    particle->az = G * particle->mass * (particle->z / (particle->mass * particle->x * particle->x + particle->y * particle->y + particle->z * particle->z)) * particle->z;
}

int main() {
    // Create an array of particles
    Particle particles[100];

    // Initialize the particles
    for (int i = 0; i < 100; i++) {
        particles[i].mass = 1.0;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }

    // Calculate the forces acting on each particle
    for (int i = 0; i < 100; i++) {
        calculate_forces(&particles[i]);
    }

    // Print the forces acting on each particle
    for (int i = 0; i < 100; i++) {
        printf("Particle %d: ax = %.2f, ay = %.2f, az = %.2f\n", i, particles[i].ax, particles[i].ay, particles[i].az);
    }

    return 0;
}