//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 100
#define TIME_STEP 0.01
#define DAMPING_COEFFICIENT 0.5

typedef struct {
    double x, y;
    double vx, vy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 200) - 100;
        particles[i].vy = (rand() % 200) - 100;
    }
}

void print_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("(%g, %g)\n", particles[i].x, particles[i].y);
    }
}

void simulate(Particle *particles, int num_steps) {
    srand(time(NULL));
    for (int step = 0; step < num_steps; step++) {
        for (int i = 0; i < NUM_PARTICLES; i++) {
            particles[i].x += particles[i].vx * TIME_STEP;
            particles[i].y += particles[i].vy * TIME_STEP;
        }
        for (int i = 0; i < NUM_PARTICLES; i++) {
            particles[i].vx -= DAMPING_COEFFICIENT * particles[i].vx * TIME_STEP;
            particles[i].vy -= DAMPING_COEFFICIENT * particles[i].vy * TIME_STEP;
        }
        if (step % 10 == 0) {
            print_particles(particles);
        }
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    init_particles(particles);
    int num_steps = 1000;
    simulate(particles, num_steps);
    return 0;
}