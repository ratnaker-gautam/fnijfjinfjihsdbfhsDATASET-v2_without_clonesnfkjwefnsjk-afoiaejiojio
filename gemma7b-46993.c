//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: minimalist
#include <stdio.h>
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

int main() {
    Particle particle1 = {
        .mass = 1e-3,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 1,
        .vy = 1,
        .vz = 0
    };

    Particle particle2 = {
        .mass = 1e-3,
        .x = 1,
        .y = 0,
        .z = 0,
        .vx = 1,
        .vy = 0,
        .vz = 0
    };

    double dt = 0.01;
    double t = 0;

    while (t < 10) {
        double dx = particle2.x - particle1.x;
        double dy = particle2.y - particle1.y;
        double dz = particle2.z - particle1.z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double acceleration = G * particle2.mass * particle1.mass / distance * distance;

        particle1.vx += acceleration * dx * dt;
        particle1.vy += acceleration * dy * dt;
        particle1.vz += acceleration * dz * dt;

        t += dt;
    }

    printf("Particle 1 position: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 1 velocity: (%f, %f, %f)\n", particle1.vx, particle1.vy, particle1.vz);

    return 0;
}