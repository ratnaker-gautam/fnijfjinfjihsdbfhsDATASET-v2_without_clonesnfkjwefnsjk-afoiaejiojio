//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define TIME_STEP 0.01
#define MAX_BODIES 100
#define MAX_STEPS 10000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

Body bodies[MAX_BODIES];
int num_bodies;

void init_body(Body *body, double x, double y, double z, double vx, double vy, double vz, double mass) {
    body->x = x;
    body->y = y;
    body->z = z;
    body->vx = vx;
    body->vy = vy;
    body->vz = vz;
    body->mass = mass;
}

void add_body(Body *body) {
    if (num_bodies >= MAX_BODIES) {
        printf("Error: Maximum number of bodies reached.\n");
        exit(1);
    }
    num_bodies++;
    bodies[num_bodies-1] = *body;
}

void update_forces(Body *body1, Body *body2, double dt) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * body1->mass * body2->mass / (r*r);
    body1->ax -= dx * f / r;
    body1->ay -= dy * f / r;
    body1->az -= dz * f / r;
    body2->ax += dx * f / r;
    body2->ay += dy * f / r;
    body2->az += dz * f / r;
}

void update_velocities(Body *body, double dt) {
    body->vx += body->ax * dt;
    body->vy += body->ay * dt;
    body->vz += body->az * dt;
}

void update_positions(Body *body, double dt) {
    body->x += body->vx * dt;
    body->y += body->vy * dt;
    body->z += body->vz * dt;
}

void simulate(int num_steps) {
    srand(time(NULL));
    for (int i = 0; i < num_steps; i++) {
        for (int j = 0; j < num_bodies; j++) {
            for (int k = j+1; k < num_bodies; k++) {
                update_forces(&bodies[j], &bodies[k], TIME_STEP);
            }
        }
        for (int j = 0; j < num_bodies; j++) {
            update_velocities(&bodies[j], TIME_STEP);
            update_positions(&bodies[j], TIME_STEP);
        }
    }
}

int main() {
    Body earth, moon;
    init_body(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_body(&moon, 384400, 0, 0, 0, 0, 0, 7.347e22);
    add_body(&earth);
    add_body(&moon);
    simulate(MAX_STEPS);
    return 0;
}