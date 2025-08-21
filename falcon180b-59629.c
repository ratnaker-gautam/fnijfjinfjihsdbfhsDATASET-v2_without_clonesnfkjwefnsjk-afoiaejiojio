//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.674e-11

#define MAX_BODIES 100
#define MAX_STEPS 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

Body bodies[MAX_BODIES];
int num_bodies = 0;

void add_body(double x, double y, double z, double vx, double vy, double vz, double mass) {
    if (num_bodies >= MAX_BODIES) {
        printf("Error: Maximum number of bodies reached.\n");
        return;
    }

    bodies[num_bodies].x = x;
    bodies[num_bodies].y = y;
    bodies[num_bodies].z = z;
    bodies[num_bodies].vx = vx;
    bodies[num_bodies].vy = vy;
    bodies[num_bodies].vz = vz;
    bodies[num_bodies].mass = mass;

    num_bodies++;
}

void calc_acceleration(Body* body1, Body* body2, double dx, double dy, double dz) {
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * body1->mass * body2->mass / (r*r);

    body1->ax -= dx * f / r;
    body1->ay -= dy * f / r;
    body1->az -= dz * f / r;

    body2->ax += dx * f / r;
    body2->ay += dy * f / r;
    body2->az += dz * f / r;
}

void update_bodies(double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        bodies[i].vz += bodies[i].az * dt;

        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    srand(time(NULL));

    add_body(0, 0, 0, 0, 0, 0, 1000000); // sun
    add_body(100000, 0, 0, 30, 0, 0, 1); // earth

    for (int i = 0; i < num_bodies; i++) {
        for (int j = i+1; j < num_bodies; j++) {
            calc_acceleration(&bodies[i], &bodies[j], bodies[j].x - bodies[i].x, bodies[j].y - bodies[i].y, bodies[j].z - bodies[i].z);
        }
    }

    double dt = 0.01;
    int steps = 0;

    while (steps < MAX_STEPS) {
        update_bodies(dt);
        steps++;
    }

    return 0;
}