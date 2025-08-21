//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void init_particle(Particle *p, double x, double y, double vx, double vy) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void print_particle(Particle p) {
    printf("Particle at (%f, %f) with velocity (%f, %f)\n", p.x, p.y, p.vx, p.vy);
}

void update_particle(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void apply_forces(Particle *p, double dt) {
    // Add your force calculations here
}

int main() {
    srand(time(NULL));

    int num_particles = 100;
    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        double x = rand() % 800 - 400;
        double y = rand() % 600 - 300;
        double vx = (rand() % 201 - 100) / 100.0;
        double vy = (rand() % 201 - 100) / 100.0;

        init_particle(&particles[i], x, y, vx, vy);
    }

    double dt = 0.01;

    while (1) {
        for (int i = 0; i < num_particles; i++) {
            print_particle(particles[i]);
        }

        apply_forces(particles, dt);

        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i], dt);
        }

        usleep(16600); // Sleep for 60 FPS
    }

    return 0;
}