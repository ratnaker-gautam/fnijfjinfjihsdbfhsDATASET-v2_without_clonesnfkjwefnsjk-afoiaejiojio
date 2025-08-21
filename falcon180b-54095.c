//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_BODIES 1000
#define GRAVITY 9.81
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

void init_bodies(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 100;
        bodies[i].y = rand() % 100;
        bodies[i].z = rand() % 100;
        bodies[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        bodies[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        bodies[i].vz = (double)rand() / RAND_MAX * 10 - 5;
        bodies[i].mass = 1;
    }
}

void calculate_accelerations(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAVITY * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].ax += force * dx / r;
                bodies[i].ay += force * dy / r;
                bodies[i].az += force * dz / r;
            }
        }
    }
}

void update_velocities(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += bodies[i].ax * TIME_STEP;
        bodies[i].vy += bodies[i].ay * TIME_STEP;
        bodies[i].vz += bodies[i].az * TIME_STEP;
    }
}

void update_positions(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
        bodies[i].z += bodies[i].vz * TIME_STEP;
    }
}

int main() {
    Body bodies[NUM_BODIES];
    init_bodies(bodies);

    while (1) {
        calculate_accelerations(bodies);
        update_velocities(bodies);
        update_positions(bodies);
    }

    return 0;
}