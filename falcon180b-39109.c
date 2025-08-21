//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define TIMESTEP 0.01
#define NUM_BODIES 3

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} body;

void calculate_accelerations(body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = 0; j < num_bodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double F = G * bodies[i].mass * bodies[j].mass / (r*r);
                bodies[i].ax += F*dx/r;
                bodies[i].ay += F*dy/r;
                bodies[i].az += F*dz/r;
            }
        }
    }
}

void update_positions(body bodies[], int num_bodies, double dt) {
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
    body bodies[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1;
        bodies[i].x = rand() % 100;
        bodies[i].y = rand() % 100;
        bodies[i].z = rand() % 100;
        bodies[i].vx = rand() % 10 - 5;
        bodies[i].vy = rand() % 10 - 5;
        bodies[i].vz = rand() % 10 - 5;
    }

    int steps = 100;
    for (int step = 0; step < steps; step++) {
        calculate_accelerations(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES, TIMESTEP);
    }

    return 0;
}