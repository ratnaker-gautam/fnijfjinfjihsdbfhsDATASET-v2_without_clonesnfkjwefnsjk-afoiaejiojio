//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define G 6.67408e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

void calculate_force(Particle *particle1, Particle *particle2) {
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;

    double force_magnitude = G * particle1->mass * particle2->mass / (dx * dx + dy * dy + dz * dz) * sqrt(dx * dx + dy * dy + dz * dz);

    particle1->vx += force_magnitude * dx / particle1->mass;
    particle1->vy += force_magnitude * dy / particle1->mass;
    particle1->vz += force_magnitude * dz / particle1->mass;
}

int main() {
    Particle particle1;
    particle1.mass = 10;
    particle1.x = 0;
    particle1.y = 0;
    particle1.z = 0;
    particle1.vx = 1;
    particle1.vy = 1;
    particle1.vz = 1;

    Particle particle2;
    particle2.mass = 20;
    particle2.x = 2;
    particle2.y = 0;
    particle2.z = 0;
    particle2.vx = 0;
    particle2.vy = 0;
    particle2.vz = 0;

    calculate_force(&particle1, &particle2);

    printf("Particle 1's new position: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 1's new velocity: (%f, %f, %f)\n", particle1.vx, particle1.vy, particle1.vz);

    return 0;
}