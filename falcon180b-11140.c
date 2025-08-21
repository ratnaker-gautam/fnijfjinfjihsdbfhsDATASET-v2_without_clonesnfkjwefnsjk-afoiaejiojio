//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 100
#define TIME_STEP 0.01
#define GRAVITY 9.81

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} particle_t;

particle_t particles[NUM_PARTICLES];

void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;

        particles[i].vx = (rand() % 100 - 50) / 50.0;
        particles[i].vy = (rand() % 100 - 50) / 50.0;
        particles[i].vz = (rand() % 100 - 50) / 50.0;

        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
    }
}

void apply_gravity(particle_t* p) {
    p->ax = 0;
    p->ay = 0;
    p->az = GRAVITY;
}

void update_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].ax * TIME_STEP;
        particles[i].vy += particles[i].ay * TIME_STEP;
        particles[i].vz += particles[i].az * TIME_STEP;

        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        particles[i].z += particles[i].vz * TIME_STEP;
    }
}

void print_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    init_particles();

    while (1) {
        apply_gravity(&particles[0]);
        update_particles();
        print_particles();
    }

    return 0;
}