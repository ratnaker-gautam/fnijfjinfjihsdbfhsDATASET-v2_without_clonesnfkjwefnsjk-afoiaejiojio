//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define MAX_STEPS 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particle(Particle *p, double x, double y, double z, double vx, double vy, double vz) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
}

void update_particle(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

void print_particle(Particle p) {
    printf("(%f, %f, %f)\n", p.x, p.y, p.z);
}

int main() {
    srand(time(0));

    Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    for (int i = 0; i < num_particles; i++) {
        init_particle(&particles[i], rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5);
        printf("Particle %d created at (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    for (int step = 0; step < MAX_STEPS; step++) {
        for (int i = 0; i < num_particles; i++) {
            update_particle(&particles[i], 0.1);
        }
    }

    return 0;
}