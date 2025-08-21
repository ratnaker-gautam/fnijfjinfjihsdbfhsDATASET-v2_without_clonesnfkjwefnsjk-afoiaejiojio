//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define TIME_STEP 0.01
#define NUM_BODIES 3

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Body;

void calculate_forces(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double F = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vx -= F * dx / r;
            bodies[i].vy -= F * dy / r;
            bodies[i].vz -= F * dz / r;
            bodies[j].vx += F * dx / r;
            bodies[j].vy += F * dy / r;
            bodies[j].vz += F * dz / r;
        }
    }
}

void update_positions(Body bodies[], int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    Body bodies[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = (double)i * 10;
        bodies[i].y = 0;
        bodies[i].z = 0;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        bodies[i].mass = 1;
    }

    int num_steps = 1000;
    for (int step = 0; step < num_steps; step++) {
        calculate_forces(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES, TIME_STEP);
    }

    return 0;
}