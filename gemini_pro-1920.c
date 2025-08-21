//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define DIM 3
#define MASSES 1000000000000000000.0
#define G 6.67408e-11

typedef struct {
    double pos[DIM], vel[DIM];
} Particle;

double distance(Particle p1, Particle p2) {
    double dx = p1.pos[0] - p2.pos[0];
    double dy = p1.pos[1] - p2.pos[1];
    double dz = p1.pos[2] - p2.pos[2];
    return sqrt(dx*dx + dy*dy + dz*dz);
}

void update_velocities(Particle particles[], size_t n) {
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            double r = distance(particles[i], particles[j]);
            double f = G * particles[i].vel[0] * particles[j].vel[0] / (r*r*r);
            double fx = f * (particles[j].pos[0] - particles[i].pos[0]) / r;
            double fy = f * (particles[j].pos[1] - particles[i].pos[1]) / r;
            double fz = f * (particles[j].pos[2] - particles[i].pos[2]) / r;
            particles[i].vel[0] -= fx;
            particles[i].vel[1] -= fy;
            particles[i].vel[2] -= fz;
            particles[j].vel[0] += fx;
            particles[j].vel[1] += fy;
            particles[j].vel[2] += fz;
        }
    }
}

void update_positions(Particle particles[], size_t n, double dt) {
    for (size_t i = 0; i < n; i++) {
        particles[i].pos[0] += particles[i].vel[0] * dt;
        particles[i].pos[1] += particles[i].vel[1] * dt;
        particles[i].pos[2] += particles[i].vel[2] * dt;
    }
}

int main() {
    size_t n = 1000;
    Particle particles[n];
    srand(time(NULL));
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < DIM; j++) {
            particles[i].pos[j] = rand() / (double)RAND_MAX;
            particles[i].vel[j] = 0.0;
        }
        particles[i].vel[0] = 0.001;
    }
    double dt = 0.01;
    for (size_t i = 0; i < 10000; i++) {
        update_velocities(particles, n);
        update_positions(particles, n, dt);
        printf("%zu\n", i);
    }
    return 0;
}