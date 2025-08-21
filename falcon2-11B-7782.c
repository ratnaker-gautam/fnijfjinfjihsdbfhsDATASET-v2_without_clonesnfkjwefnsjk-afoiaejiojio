//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_PARTICLES 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double m;
} Particle;

Particle particles[MAX_PARTICLES];

double potential(Particle* p1, Particle* p2) {
    double dx = p1->x - p2->x;
    double dy = p1->y - p2->y;
    double dz = p1->z - p2->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    return -1.0 / r;
}

double force(Particle* p1, Particle* p2) {
    double dx = p1->x - p2->x;
    double dy = p1->y - p2->y;
    double dz = p1->z - p2->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    return -1.0 / r / r;
}

void update(Particle* p, double dt) {
    double fx = force(p, &particles[0]);
    double fy = force(p, &particles[1]);
    double fz = force(p, &particles[2]);

    double m = p->m;
    double vx = p->vx + fx * dt / m;
    double vy = p->vy + fy * dt / m;
    double vz = p->vz + fz * dt / m;

    p->x += vx * dt;
    p->y += vy * dt;
    p->z += vz * dt;
}

int main() {
    double dt = 0.01;
    double t = 0.0;

    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 1000.0 - 500.0;
        particles[i].y = (double)rand() / RAND_MAX * 1000.0 - 500.0;
        particles[i].z = (double)rand() / RAND_MAX * 1000.0 - 500.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
        particles[i].m = 1.0;
    }

    while (t < 10.0) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            for (int j = 0; j < MAX_PARTICLES; j++) {
                if (i!= j) {
                    particles[i].m += particles[j].m;
                }
            }
        }

        for (int i = 0; i < MAX_PARTICLES; i++) {
            double fx = force(&particles[i], &particles[0]);
            double fy = force(&particles[i], &particles[1]);
            double fz = force(&particles[i], &particles[2]);

            double m = particles[i].m;
            double vx = particles[i].vx + fx * dt / m;
            double vy = particles[i].vy + fy * dt / m;
            double vz = particles[i].vz + fz * dt / m;

            particles[i].x += vx * dt;
            particles[i].y += vy * dt;
            particles[i].z += vz * dt;
        }

        t += dt;
    }

    return 0;
}