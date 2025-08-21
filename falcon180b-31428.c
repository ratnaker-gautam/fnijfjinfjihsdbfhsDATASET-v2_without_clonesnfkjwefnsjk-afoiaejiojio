//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 1000
#define GRAVITY 0.1
#define DAMPING 0.99
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} particle_t;

particle_t particles[NUM_PARTICLES];

void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }
}

void update_particles(double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].vx * DAMPING * dt;
        particles[i].vy += particles[i].vy * DAMPING * dt;
        particles[i].vz += particles[i].vz * DAMPING * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void apply_gravity(double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += GRAVITY * dt;
        particles[i].vy += GRAVITY * dt;
        particles[i].vz += GRAVITY * dt;
    }
}

void print_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("%.2f, %.2f, %.2f\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    init_particles();

    while (1) {
        update_particles(TIME_STEP);
        apply_gravity(TIME_STEP);
        print_particles();
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}