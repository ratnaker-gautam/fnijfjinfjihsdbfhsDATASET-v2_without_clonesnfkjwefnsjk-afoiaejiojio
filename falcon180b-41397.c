//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 5000
#define BOX_WIDTH 1000
#define BOX_HEIGHT 1000
#define BOX_DEPTH 1000

typedef struct {
    double x, y, z, vx, vy, vz;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_WIDTH;
        particles[i].y = rand() % BOX_HEIGHT;
        particles[i].z = rand() % BOX_DEPTH;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vz = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].z += particles[i].vz;
    }
}

void print_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%lf, %lf, %lf)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        update_particles(particles);
        print_particles(particles);
        usleep(100000);
    }

    return 0;
}