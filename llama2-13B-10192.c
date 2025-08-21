//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1
#define WALL_RESISTANCE 10

typedef struct {
    double x, y, vx, vy;
} Particle;

typedef struct {
    Particle particles[100];
    int numParticles;
} System;

void initSystem(System *sys) {
    for (int i = 0; i < 100; i++) {
        Particle *particle = &sys->particles[i];
        particle->x = (double)rand() / RAND_MAX * 10 - 5;
        particle->y = (double)rand() / RAND_MAX * 10 - 5;
        particle->vx = (double)rand() / RAND_MAX * 2 - 1;
        particle->vy = (double)rand() / RAND_MAX * 2 - 1;
    }
    sys->numParticles = 100;
}

void updateSystem(System *sys, double dt) {
    for (int i = 0; i < sys->numParticles; i++) {
        Particle *particle = &sys->particles[i];
        particle->x += particle->vx * dt;
        particle->y += particle->vy * dt;
        if (particle->x < 0 || particle->x > 10 ||
                particle->y < 0 || particle->y > 10) {
            particle->vx = (double)rand() / RAND_MAX * 2 - 1;
            particle->vy = (double)rand() / RAND_MAX * 2 - 1;
        }
        if (particle->x < WALL_THICKNESS) {
            particle->vx = -WALL_RESISTANCE * (particle->vx - WALL_THICKNESS);
        }
        if (particle->y < WALL_THICKNESS) {
            particle->vy = -WALL_RESISTANCE * (particle->vy - WALL_THICKNESS);
        }
    }
}

void drawSystem(System *sys) {
    for (int i = 0; i < sys->numParticles; i++) {
        Particle *particle = &sys->particles[i];
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n",
               i, particle->x, particle->y, particle->vx, particle->vy);
    }
}

int main() {
    System sys;
    initSystem(&sys);
    for (int i = 0; i < 1000; i++) {
        updateSystem(&sys, 0.01);
        drawSystem(&sys);
    }
    return 0;
}