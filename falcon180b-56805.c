//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359

typedef struct {
    double x, y, z;
} Vector3;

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

void apply_gravity(Particle *p, double dt) {
    p->vz -= 9.81 * dt;
}

void apply_drag(Particle *p, double dt) {
    p->vx *= 0.99;
    p->vy *= 0.99;
    p->vz *= 0.99;
}

void print_particle(Particle *p) {
    printf("(%f, %f, %f)\n", p->x, p->y, p->z);
}

void simulate_particle(Particle *p, double dt) {
    update_particle(p, dt);
    apply_gravity(p, dt);
    apply_drag(p, dt);
}

int main() {
    srand(time(NULL));

    Particle particle;
    init_particle(&particle, 0, 0, 0, 0, 0, 0);

    double dt = 0.01;

    while (1) {
        simulate_particle(&particle, dt);
        print_particle(&particle);
        usleep(100000);
    }

    return 0;
}