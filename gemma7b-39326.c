//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant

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
    particle->vx += ax * 0.1;
    particle->vy += ay * 0.1;
    particle->vz += az * 0.1;
}

int main() {
    Particle particle1 = {1e-3, 0, 0, 0, 0, 0, 0};
    Particle particle2 = {2e-3, 1, 0, 0, 0, 0, 0};

    for (int i = 0; i < 1000; i++) {
        calculate_acceleration(&particle1);
        calculate_acceleration(&particle2);

        particle1.x += particle1.vx * 0.1;
        particle1.y += particle1.vy * 0.1;
        particle1.z += particle1.vz * 0.1;

        particle2.x += particle2.vx * 0.1;
        particle2.y += particle2.vy * 0.1;
        particle2.z += particle2.vz * 0.1;
    }

    return 0;
}