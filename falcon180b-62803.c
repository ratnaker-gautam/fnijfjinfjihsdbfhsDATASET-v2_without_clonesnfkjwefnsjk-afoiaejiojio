//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define R 6371e3 // Radius of Earth

#define NUM_BODIES 10
#define TIME_STEP 0.01
#define SIMULATION_TIME 10000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

void initBodies(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 1000000;
        bodies[i].y = rand() % 1000000;
        bodies[i].z = rand() % 1000000;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        bodies[i].ax = 0;
        bodies[i].ay = 0;
        bodies[i].az = 0;
        bodies[i].mass = rand() % 1000000;
    }
}

void applyGravity(Body bodies[NUM_BODIES], int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        for (int j = i + 1; j < numBodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double force = G * bodies[i].mass * bodies[j].mass / (r*r);
            bodies[i].ax += dx*force;
            bodies[i].ay += dy*force;
            bodies[i].az += dz*force;
            bodies[j].ax -= dx*force;
            bodies[j].ay -= dy*force;
            bodies[j].az -= dz*force;
        }
    }
}

void updateVelocity(Body bodies[NUM_BODIES], int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].vx += bodies[i].ax*dt;
        bodies[i].vy += bodies[i].ay*dt;
        bodies[i].vz += bodies[i].az*dt;
    }
}

void updatePosition(Body bodies[NUM_BODIES], int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx*dt;
        bodies[i].y += bodies[i].vy*dt;
        bodies[i].z += bodies[i].vz*dt;
    }
}

int main() {
    srand(time(NULL));
    Body bodies[NUM_BODIES];
    initBodies(bodies);

    double dt = TIME_STEP;
    double t = 0;
    while (t < SIMULATION_TIME) {
        applyGravity(bodies, NUM_BODIES, dt);
        updateVelocity(bodies, NUM_BODIES, dt);
        updatePosition(bodies, NUM_BODIES, dt);
        t += dt;
    }

    return 0;
}