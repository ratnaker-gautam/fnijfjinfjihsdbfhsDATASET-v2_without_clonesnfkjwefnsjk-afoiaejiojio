//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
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
    // Define two particles
    Particle particle1 = {
        .mass = 10,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    Particle particle2 = {
        .mass = 20,
        .x = 10,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    // Calculate the force between the particles
    double force_x = (G * particle1.mass * particle2.mass) / (particle1.x - particle2.x) * (particle1.y - particle2.y);
    double force_y = (G * particle1.mass * particle2.mass) / (particle1.x - particle2.x) * (particle1.y - particle2.y);

    // Apply the force to the particles
    particle1.vx += force_x / particle1.mass;
    particle1.vy += force_y / particle1.mass;

    particle2.vx -= force_x / particle2.mass;
    particle2.vy -= force_y / particle2.mass;

    // Simulate the motion of the particles
    for (int i = 0; i < 1000; i++) {
        particle1.x += particle1.vx * 0.01;
        particle1.y += particle1.vy * 0.01;

        particle2.x -= particle2.vx * 0.01;
        particle2.y -= particle2.vy * 0.01;
    }

    // Print the final positions of the particles
    printf("Particle 1 position: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 2 position: (%f, %f, %f)\n", particle2.x, particle2.y, particle2.z);

    return 0;
}