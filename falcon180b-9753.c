//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define TIMESTEP 1e-6
#define MAX_TIME 100000
#define MAX_BODIES 100
#define EPSILON 1e-9

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} Body;

void advance(Body bodies[], int nbodies, double dt) {
    for (int i = 0; i < nbodies; i++) {
        for (int j = 0; j < nbodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].ax -= force * dx / r;
                bodies[i].ay -= force * dy / r;
                bodies[i].az -= force * dz / r;
            }
        }
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        bodies[i].vz += bodies[i].az * dt;
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

int main() {
    int nbodies = 2;
    Body bodies[nbodies];
    bodies[0].mass = 1;
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].z = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;
    bodies[0].vz = 0;
    bodies[1].mass = 1;
    bodies[1].x = 1;
    bodies[1].y = 0;
    bodies[1].z = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 0;
    bodies[1].vz = 0;
    double dt = TIMESTEP;
    int steps = 0;
    while (dt > EPSILON && steps < MAX_TIME) {
        advance(bodies, nbodies, dt);
        dt = fmin(dt, TIMESTEP);
        steps++;
    }
    return 0;
}