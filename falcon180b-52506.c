//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LENGTH 1000
#define WIDTH 1000
#define HEIGHT 1000
#define NUM_PARTICLES 100000
#define GRAVITY 9.8
#define DAMPING 0.5
#define TIME_STEP 0.01

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} particle;

void init_particles(particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % LENGTH;
        particles[i].y = rand() % WIDTH;
        particles[i].z = rand() % HEIGHT;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }
}

void update_particles(particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].vy * dt;
        particles[i].vy += particles[i].vz * dt;
        particles[i].vz += GRAVITY * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
        particles[i].vx *= DAMPING;
        particles[i].vy *= DAMPING;
        particles[i].vz *= DAMPING;
    }
}

void print_particles(particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("(%f, %f, %f)\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    particle particles[NUM_PARTICLES];
    init_particles(particles);

    for (int i = 0; i < 1000; i++) {
        update_particles(particles, TIME_STEP);
        print_particles(particles);
    }

    return 0;
}