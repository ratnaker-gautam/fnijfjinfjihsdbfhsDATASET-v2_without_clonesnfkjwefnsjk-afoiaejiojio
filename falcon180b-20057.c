//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 100.0
#define TIME_STEP 0.001

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (double)rand() / RAND_MAX * BOX_SIZE;
        particles[i].y = (double)rand() / RAND_MAX * BOX_SIZE;
        particles[i].z = (double)rand() / RAND_MAX * BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].vy = (double)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].vz = (double)rand() / RAND_MAX * 10.0 - 5.0;
    }
}

void update_particles(Particle *particles, double dt) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%lf, %lf, %lf)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    int steps = 100;
    double dt = TIME_STEP;

    while (steps-- > 0) {
        update_particles(particles, dt);
        print_particles(particles);
    }

    return 0;
}