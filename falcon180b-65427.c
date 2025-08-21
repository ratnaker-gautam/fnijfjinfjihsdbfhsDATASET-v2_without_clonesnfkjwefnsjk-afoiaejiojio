//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000 // Number of particles
#define L 1.0 // Length of the simulation box
#define T 10.0 // Time interval for the simulation
#define DT 0.001 // Time step for the simulation
#define PI 3.14159265358979323846 // Value of pi

typedef struct {
    double x; // Position of the particle
    double vx; // Velocity of the particle
} Particle;

void init(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x = (double)i / N * L; // Initialize particle positions
        particles[i].vx = (double)rand() / RAND_MAX * 2 * L / N - L / N; // Initialize particle velocities
    }
}

void boundary(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        if (particles[i].x < 0) {
            particles[i].x += L;
        } else if (particles[i].x > L) {
            particles[i].x -= L;
        }
    }
}

void verlet(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DT; // Update particle positions
        particles[i].vx += particles[i].vx * DT; // Update particle velocities
    }
}

void output(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d %f %f\n", i, particles[i].x, particles[i].vx); // Output particle positions and velocities
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    Particle particles[N];
    init(particles);
    while (1) {
        boundary(particles);
        verlet(particles);
        output(particles);
    }
    return 0;
}