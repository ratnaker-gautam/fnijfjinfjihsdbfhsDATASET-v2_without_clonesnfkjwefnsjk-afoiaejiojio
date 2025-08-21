//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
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

void calculateForce(Particle *particle1, Particle *particle2) {
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double force = G * particle1->mass * particle2->mass / distance * distance;

    particle1->vx += force * dx / particle1->mass;
    particle1->vy += force * dy / particle1->mass;
    particle1->vz += force * dz / particle1->mass;
}

int main() {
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

    int time = 0;

    while (time < 100) {
        calculateForce(&particle1, &particle2);

        particle1.x += particle1.vx * time / 1000;
        particle1.y += particle1.vy * time / 1000;
        particle1.z += particle1.vz * time / 1000;

        particle2.x += particle2.vx * time / 1000;
        particle2.y += particle2.vy * time / 1000;
        particle2.z += particle2.vz * time / 1000;

        time++;
    }

    return 0;
}