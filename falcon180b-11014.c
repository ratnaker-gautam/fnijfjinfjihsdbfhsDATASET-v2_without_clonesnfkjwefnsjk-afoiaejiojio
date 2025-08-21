//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000 // number of particles
#define DT 0.001 // time step
#define G 9.8 // gravity constant
#define PI 3.14159265358979323846 // pi

// initialize the position and velocity of particles
void init_particles(double particles[][3]) {
    for (int i = 0; i < N; i++) {
        particles[i][0] = (double) rand() / RAND_MAX * 2 - 1; // x position
        particles[i][1] = (double) rand() / RAND_MAX * 2 - 1; // y position
        particles[i][2] = (double) rand() / RAND_MAX * 2 - 1; // z position
    }
}

// compute the force between particles
void compute_forces(double particles[][3], double forces[][3]) {
    for (int i = 0; i < N; i++) {
        forces[i][0] = 0;
        forces[i][1] = 0;
        forces[i][2] = 0;
    }

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[j][0] - particles[i][0];
            double dy = particles[j][1] - particles[i][1];
            double dz = particles[j][2] - particles[i][2];
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r < 1) {
                double f = G / r * r;
                forces[i][0] += dx * f;
                forces[i][1] += dy * f;
                forces[i][2] += dz * f;
            }
        }
    }
}

// update the position and velocity of particles
void update_particles(double particles[][3], double forces[][3], double dt) {
    for (int i = 0; i < N; i++) {
        particles[i][0] += dt * particles[i][2];
        particles[i][1] += dt * particles[i][1];
        particles[i][2] += dt * particles[i][0];
    }
}

int main() {
    srand(time(NULL));

    double particles[N][3];
    double forces[N][3];

    init_particles(particles);

    while (1) {
        compute_forces(particles, forces);
        update_particles(particles, forces, DT);
    }

    return 0;
}