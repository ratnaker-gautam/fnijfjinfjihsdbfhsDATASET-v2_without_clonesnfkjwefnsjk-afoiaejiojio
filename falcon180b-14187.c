//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 500

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle *particles) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 100 - 50) / 100.0;
        particles[i].vy = (rand() % 100 - 50) / 100.0;
        particles[i].vz = (rand() % 100 - 50) / 100.0;
    }
}

void print_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("%.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

void simulate(Particle *particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    double dt = 0.01;
    int num_steps = 100;

    for (int i = 0; i < num_steps; i++) {
        simulate(particles, dt);
        print_particles(particles);
    }

    return 0;
}