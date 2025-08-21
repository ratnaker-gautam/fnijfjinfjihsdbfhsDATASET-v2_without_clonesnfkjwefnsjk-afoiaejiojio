//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

void init_particle(Particle *p, double x, double y, double z, double vx, double vy, double vz) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->ax = 0;
    p->ay = 0;
    p->az = 0;
}

void apply_forces(Particle *p, double dt) {
    p->ax = 0;
    p->ay = GRAVITY;
    p->az = 0;

    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;

    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

void print_particle(Particle *p) {
    printf("(%f, %f, %f)\n", p->x, p->y, p->z);
}

int main() {
    srand(time(NULL));

    Particle ball;
    init_particle(&ball, 0, 0, 10, 0, 0, 0);

    while (1) {
        apply_forces(&ball, TIME_STEP);
        print_particle(&ball);
    }

    return 0;
}