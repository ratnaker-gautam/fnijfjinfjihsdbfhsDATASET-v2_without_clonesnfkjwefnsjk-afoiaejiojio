//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <math.h>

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

void calculate_force(Particle *particle, Particle *other_particle) {
    double dx = other_particle->x - particle->x;
    double dy = other_particle->y - particle->y;
    double dz = other_particle->z - particle->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double force = G * particle->mass * other_particle->mass / distance * distance;

    particle->vx += force * dx / particle->mass;
    particle->vy += force * dy / particle->mass;
    particle->vz += force * dz / particle->mass;
}

int main() {
    Particle particle1 = {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    Particle particle2 = {2.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    int timestep = 0;

    while (timestep < 100) {
        calculate_force(&particle1, &particle2);
        calculate_force(&particle2, &particle1);

        particle1.x += particle1.vx * timestep;
        particle1.y += particle1.vy * timestep;
        particle1.z += particle1.vz * timestep;

        particle2.x += particle2.vx * timestep;
        particle2.y += particle2.vy * timestep;
        particle2.z += particle2.vz * timestep;

        timestep++;
    }

    return 0;
}