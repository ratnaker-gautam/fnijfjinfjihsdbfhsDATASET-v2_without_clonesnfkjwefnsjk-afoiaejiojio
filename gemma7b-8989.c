//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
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

void calculate_acceleration(Particle *particle, Particle *other_particle) {
    double dx = other_particle->x - particle->x;
    double dy = other_particle->y - particle->y;
    double dz = other_particle->z - particle->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double acceleration = G * other_particle->mass / distance * distance;

    particle->vx += acceleration * dx / particle->mass;
    particle->vy += acceleration * dy / particle->mass;
    particle->vz += acceleration * dz / particle->mass;
}

int main() {
    Particle particle1 = {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    Particle particle2 = {2.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    int num_steps = 1000;

    for (int step = 0; step < num_steps; step++) {
        calculate_acceleration(&particle1, &particle2);
        calculate_acceleration(&particle2, &particle1);

        particle1.x += particle1.vx * 0.01;
        particle1.y += particle1.vy * 0.01;
        particle1.z += particle1.vz * 0.01;

        particle2.x += particle2.vx * 0.01;
        particle2.y += particle2.vy * 0.01;
        particle2.z += particle2.vz * 0.01;
    }

    printf("Particle 1 position: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 2 position: (%f, %f, %f)\n", particle2.x, particle2.y, particle2.z);

    return 0;
}