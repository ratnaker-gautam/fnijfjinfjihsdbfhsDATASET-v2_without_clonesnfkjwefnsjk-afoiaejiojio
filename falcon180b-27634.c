//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_PARTICLES 100
#define PARTICLE_SPEED 0.1
#define BOX_SIZE 10

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * PARTICLE_SPEED - PARTICLE_SPEED / 2;
        particles[i].vy = (double)rand() / RAND_MAX * PARTICLE_SPEED - PARTICLE_SPEED / 2;
    }
}

void update_particles(Particle *particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        if (particles[i].x < 0) {
            particles[i].x = BOX_SIZE;
        } else if (particles[i].x > BOX_SIZE) {
            particles[i].x = 0;
        }

        if (particles[i].y < 0) {
            particles[i].y = BOX_SIZE;
        } else if (particles[i].y > BOX_SIZE) {
            particles[i].y = 0;
        }
    }
}

void print_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f)\n", i, particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    for (int i = 0; i < 100; i++) {
        update_particles(particles, 0.1);
        print_particles(particles);
    }

    return 0;
}