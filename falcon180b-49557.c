//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define NUM_ITERATIONS 10000

typedef struct {
    double x, y;
    double vx, vy;
    double ax, ay;
} Particle;

void init_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; ++i) {
        particles[i].x = rand() % 800 - 400;
        particles[i].y = rand() % 600 - 300;
        particles[i].vx = (rand() % 20 - 10) / 10.0;
        particles[i].vy = (rand() % 20 - 10) / 10.0;
        particles[i].ax = 0;
        particles[i].ay = 0;
    }
}

void update_particles(Particle *particles, double dt) {
    int i;
    for (i = 0; i < NUM_PARTICLES; ++i) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;

        particles[i].ax = particles[i].ax * 0.99;
        particles[i].ay = particles[i].ay * 0.99;
    }
}

void draw_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; ++i) {
        printf("%.2f,%.2f ", particles[i].x, particles[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    double dt = 0.01;
    int iter = 0;
    while (iter++ < NUM_ITERATIONS) {
        update_particles(particles, dt);
        draw_particles(particles);
    }

    return 0;
}