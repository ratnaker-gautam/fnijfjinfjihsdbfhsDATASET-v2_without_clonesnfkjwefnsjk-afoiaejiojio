//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000000
#define G 6.67408e-11

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double m;
} particle;

particle particles[N];

void init_particles() {
    for (int i = 0; i < N; i++) {
        particles[i].x = (rand() / (RAND_MAX + 1.0)) * 1e12;
        particles[i].y = (rand() / (RAND_MAX + 1.0)) * 1e12;
        particles[i].z = (rand() / (RAND_MAX + 1.0)) * 1e12;
        particles[i].vx = (rand() / (RAND_MAX + 1.0)) * 1e3;
        particles[i].vy = (rand() / (RAND_MAX + 1.0)) * 1e3;
        particles[i].vz = (rand() / (RAND_MAX + 1.0)) * 1e3;
        particles[i].m = (rand() / (RAND_MAX + 1.0)) * 1e24;
    }
}

void update_particles(double dt) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * particles[i].m * particles[j].m / (r * r * r);
            particles[i].vx += f * dx / particles[i].m * dt;
            particles[i].vy += f * dy / particles[i].m * dt;
            particles[i].vz += f * dz / particles[i].m * dt;
            particles[j].vx -= f * dx / particles[j].m * dt;
            particles[j].vy -= f * dy / particles[j].m * dt;
            particles[j].vz -= f * dz / particles[j].m * dt;
        }
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

int main() {
    init_particles();
    for (int i = 0; i < 1000; i++) {
        update_particles(1e-3);
    }
    return 0;
}