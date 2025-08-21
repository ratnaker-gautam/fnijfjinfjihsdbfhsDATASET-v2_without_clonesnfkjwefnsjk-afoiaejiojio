//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 1000
#define GRAVITY 0.1
#define DAMPING 0.95

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 2 - 1) * GRAVITY;
        particles[i].vy = (rand() % 2 - 1) * GRAVITY;
        particles[i].vz = (rand() % 2 - 1) * GRAVITY;
    }
}

void update_particles(Particle *particles, double dt) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
        particles[i].vx *= DAMPING;
        particles[i].vy *= DAMPING;
        particles[i].vz *= DAMPING;
    }
}

void print_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    double dt = 0.01;
    int steps = 1000;

    printf("Initial positions:\n");
    print_particles(particles);

    while (steps--) {
        update_particles(particles, dt);
    }

    printf("Final positions:\n");
    print_particles(particles);

    return 0;
}