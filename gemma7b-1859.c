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

void calculate_acceleration(Particle *particle) {
    double ax = 0, ay = 0, az = 0;
    for (Particle *other = particle; other != particle; other++) {
        double dx = other->x - particle->x;
        double dy = other->y - particle->y;
        double dz = other->z - particle->z;
        double distance = sqrt(dx * dx + dy * dy + dz * dz);
        double force = G * particle->mass * other->mass / distance * distance;
        ax += force * dx / particle->mass;
        ay += force * dy / particle->mass;
        az += force * dz / particle->mass;
    }
    particle->vx += ax * 0.01;
    particle->vy += ay * 0.01;
    particle->vz += az * 0.01;
}

int main() {
    Particle particle1 = {1e-3, 0, 0, 0, 0, 0, 0};
    Particle particle2 = {1e-3, 1, 0, 0, 0, 0, 0};
    Particle particle3 = {1e-3, 0, 1, 0, 0, 0, 0};

    int n_steps = 100000;
    for (int i = 0; i < n_steps; i++) {
        calculate_acceleration(&particle1);
        calculate_acceleration(&particle2);
        calculate_acceleration(&particle3);

        particle1.x += particle1.vx * 0.01;
        particle1.y += particle1.vy * 0.01;
        particle1.z += particle1.vz * 0.01;

        particle2.x += particle2.vx * 0.01;
        particle2.y += particle2.vy * 0.01;
        particle2.z += particle2.vz * 0.01;

        particle3.x += particle3.vx * 0.01;
        particle3.y += particle3.vy * 0.01;
        particle3.z += particle3.vz * 0.01;
    }

    printf("Final positions:\n");
    printf("Particle 1: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 2: (%f, %f, %f)\n", particle2.x, particle2.y, particle2.z);
    printf("Particle 3: (%f, %f, %f)\n", particle3.x, particle3.y, particle3.z);

    return 0;
}