//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8 // in m/s^2
#define WALL_STRENGTH 10 // in N

typedef struct {
    double mass; // in kg
    double position[3]; // in m
    double velocity[3]; // in m/s
    double acceleration[3]; // in m/s^2
} Particle;

typedef struct {
    Particle particles[10];
    int num_particles;
} System;

void init_particles(System *sys) {
    int i;
    for (i = 0; i < 10; i++) {
        sys->particles[i].mass = 1.0;
        sys->particles[i].position[0] = (double)i * 0.1;
        sys->particles[i].velocity[0] = 0.0;
        sys->particles[i].acceleration[0] = 0.0;
    }
    sys->num_particles = 10;
}

void update_particles(System *sys) {
    int i;
    for (i = 0; i < sys->num_particles; i++) {
        double gravity_force = GRAVITY * sys->particles[i].mass;
        double wall_force = WALL_STRENGTH * (sys->particles[i].position[0] - 0.5);
        sys->particles[i].acceleration[0] = gravity_force + wall_force;
        sys->particles[i].velocity[0] += sys->particles[i].acceleration[0];
        sys->particles[i].position[0] += sys->particles[i].velocity[0];
    }
}

void draw_particles(System *sys) {
    int i;
    for (i = 0; i < sys->num_particles; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f) m/s\n", i, sys->particles[i].position[0], sys->particles[i].position[1], sys->particles[i].position[2]);
    }
}

int main() {
    System sys;
    init_particles(&sys);
    for (int i = 0; i < 1000; i++) {
        update_particles(&sys);
        draw_particles(&sys);
    }
    return 0;
}