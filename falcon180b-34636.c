//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_BODIES 100
#define GRAVITY 9.81
#define TIME_STEP 0.001
#define MAX_TIME 10.0

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az;
} Body;

Body bodies[NUM_BODIES];

void initBodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 1000;
        bodies[i].y = rand() % 1000;
        bodies[i].z = rand() % 1000;
        bodies[i].vx = rand() % 10 - 5;
        bodies[i].vy = rand() % 10 - 5;
        bodies[i].vz = rand() % 10 - 5;
        bodies[i].ax = bodies[i].vy * GRAVITY;
        bodies[i].ay = bodies[i].vx * GRAVITY;
        bodies[i].az = bodies[i].vz * GRAVITY;
    }
}

void updateBodies(double dt) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        bodies[i].vz += bodies[i].az * dt;
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void printBodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: (%f, %f, %f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    srand(time(NULL));
    initBodies();

    double t = 0.0;
    while (t < MAX_TIME) {
        updateBodies(TIME_STEP);
        t += TIME_STEP;
        printBodies();
    }

    return 0;
}