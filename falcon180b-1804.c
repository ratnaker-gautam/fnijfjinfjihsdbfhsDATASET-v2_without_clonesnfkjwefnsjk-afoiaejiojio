//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 1000
#define GRAVITY 0.1
#define DAMPING 0.01
#define TIME_STEP 0.01
#define INITIAL_SPEED 0.1

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

void init(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = INITIAL_SPEED * (rand() % 2? 1 : -1);
        particles[i].vy = INITIAL_SPEED * (rand() % 2? 1 : -1);
        particles[i].vz = INITIAL_SPEED * (rand() % 2? 1 : -1);
    }
}

void update(Particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].ax = particles[i].vx;
        particles[i].ay = particles[i].vy;
        particles[i].az = particles[i].vz;
        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;
        particles[i].vz += particles[i].az * dt;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void apply_gravity(Particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].ax -= GRAVITY * dt;
        particles[i].ay -= GRAVITY * dt;
        particles[i].az -= GRAVITY * dt;
    }
}

void apply_damping(Particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx *= pow(DAMPING, dt);
        particles[i].vy *= pow(DAMPING, dt);
        particles[i].vz *= pow(DAMPING, dt);
    }
}

void print_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f, %f) -> (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].vx, particles[i].vy, particles[i].vz);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    init(particles);

    for (int i = 0; i < 1000; i++) {
        update(particles, TIME_STEP);
        apply_gravity(particles, TIME_STEP);
        apply_damping(particles, TIME_STEP);
        print_particles(particles);
    }

    return 0;
}