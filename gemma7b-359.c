//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: unmistakable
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

    double time = 0.0;
    double dt = 0.01;

    while (time < 10.0) {
        calculate_acceleration(&particle1, &particle2);
        calculate_acceleration(&particle2, &particle1);

        particle1.x += particle1.vx * dt;
        particle1.y += particle1.vy * dt;
        particle1.z += particle1.vz * dt;

        particle2.x += particle2.vx * dt;
        particle2.y += particle2.vy * dt;
        particle2.z += particle2.vz * dt;

        time += dt;
    }

    printf("Particle 1 position: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 2 position: (%f, %f, %f)\n", particle2.x, particle2.y, particle2.z);

    return 0;
}