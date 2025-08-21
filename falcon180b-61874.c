//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 10000
#define BOX_SIZE 100

struct Particle {
    double x, y, z;
    double vx, vy, vz;
};

void init_particles(struct Particle *particles, int num_particles) {
    srand(time(NULL));
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vz = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void update_particles(struct Particle *particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(struct Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    struct Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;
    init_particles(particles, num_particles);

    double dt = 0.01;
    int steps = 100;

    for (int i = 0; i < steps; i++) {
        update_particles(particles, num_particles, dt);
        print_particles(particles, num_particles);
    }

    return 0;
}