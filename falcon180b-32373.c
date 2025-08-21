//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define G 6.674e-11
#define TIME_STEP 0.01
#define NUM_BODIES 3
#define NUM_STEPS 1000

struct body {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
};

void nbody_simulation(struct body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].ax = bodies[i].ay = bodies[i].az = 0.0;
        for (int j = 0; j < num_bodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double force_mag = G * bodies[i].mass * bodies[j].mass / pow(r, 2);
                double vx = dx / r;
                double vy = dy / r;
                double vz = dz / r;
                bodies[i].ax += vx * force_mag;
                bodies[i].ay += vy * force_mag;
                bodies[i].az += vz * force_mag;
            }
        }
    }

    for (int i = 0; i < num_bodies; i++) {
        bodies[i].vx += bodies[i].ax * TIME_STEP;
        bodies[i].vy += bodies[i].ay * TIME_STEP;
        bodies[i].vz += bodies[i].az * TIME_STEP;

        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
        bodies[i].z += bodies[i].vz * TIME_STEP;
    }
}

int main() {
    struct body bodies[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 1000;
        bodies[i].y = rand() % 1000;
        bodies[i].z = rand() % 1000;
        bodies[i].vx = rand() % 10 - 5;
        bodies[i].vy = rand() % 10 - 5;
        bodies[i].vz = rand() % 10 - 5;
        bodies[i].mass = rand() % 1000 + 1;
    }

    for (int step = 0; step < NUM_STEPS; step++) {
        nbody_simulation(bodies, NUM_BODIES);
    }

    return 0;
}