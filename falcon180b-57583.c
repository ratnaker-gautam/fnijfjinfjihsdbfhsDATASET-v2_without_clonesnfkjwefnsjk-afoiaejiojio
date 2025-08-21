//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRAVITY 9.81
#define DAMPING 0.1
#define TIMESTEP 0.01
#define NUM_BODIES 100
#define MAX_STEPS 5000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Body;

void initBodies(Body bodies[], int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x = rand() % 10 - 5;
        bodies[i].y = rand() % 10 - 5;
        bodies[i].z = rand() % 10 - 5;
        bodies[i].vx = (rand() % 10 - 5) / 10.0;
        bodies[i].vy = (rand() % 10 - 5) / 10.0;
        bodies[i].vz = (rand() % 10 - 5) / 10.0;
    }
}

void applyGravity(Body bodies[], int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].ax = 0;
        bodies[i].ay = GRAVITY;
        bodies[i].az = 0;
    }
}

void applyDamping(Body bodies[], int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].vx *= DAMPING;
        bodies[i].vy *= DAMPING;
        bodies[i].vz *= DAMPING;
    }
}

void simulateStep(Body bodies[], int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * TIMESTEP;
        bodies[i].y += bodies[i].vy * TIMESTEP;
        bodies[i].z += bodies[i].vz * TIMESTEP;
    }
}

int main() {
    srand(time(NULL));

    Body bodies[NUM_BODIES];
    initBodies(bodies, NUM_BODIES);

    int steps = 0;
    while (steps < MAX_STEPS) {
        applyGravity(bodies, NUM_BODIES);
        applyDamping(bodies, NUM_BODIES);
        simulateStep(bodies, NUM_BODIES);

        steps++;
    }

    return 0;
}