//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * 5 - 2.5;
        particles[i].vy = (double)rand() / RAND_MAX * 5 - 2.5;
        particles[i].vz = (double)rand() / RAND_MAX * 5 - 2.5;
    }
}

void simulate(Particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("(%f, %f, %f)\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        simulate(particles, 0.01);
        print_particles(particles);
    }

    return 0;
}