//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
// Donald Knuth's Solar System Simulation in C
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159
#define G 6.67408e-11
#define AU 149597890

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double mass;
    Vector pos;
    Vector vel;
} Body;

void init_bodies(Body *bodies, int nbodies) {
    for (int i = 0; i < nbodies; i++) {
        bodies[i].mass = 1.0;
        bodies[i].pos.x = 0.0;
        bodies[i].pos.y = 0.0;
        bodies[i].pos.z = 0.0;
        bodies[i].vel.x = 0.0;
        bodies[i].vel.y = 0.0;
        bodies[i].vel.z = 0.0;
    }
}

void update_bodies(Body *bodies, int nbodies, double dt) {
    for (int i = 0; i < nbodies; i++) {
        for (int j = 0; j < nbodies; j++) {
            if (i != j) {
                Vector r = {bodies[j].pos.x - bodies[i].pos.x,
                            bodies[j].pos.y - bodies[i].pos.y,
                            bodies[j].pos.z - bodies[i].pos.z};
                double dist = sqrt(r.x*r.x + r.y*r.y + r.z*r.z);
                double F = G * bodies[i].mass * bodies[j].mass / (dist * dist);
                Vector f = {F * r.x / dist, F * r.y / dist, F * r.z / dist};
                bodies[i].vel.x += f.x * dt;
                bodies[i].vel.y += f.y * dt;
                bodies[i].vel.z += f.z * dt;
            }
        }
        bodies[i].pos.x += bodies[i].vel.x * dt;
        bodies[i].pos.y += bodies[i].vel.y * dt;
        bodies[i].pos.z += bodies[i].vel.z * dt;
    }
}

int main() {
    srand(time(NULL));
    const int nbodies = 10;
    Body bodies[nbodies];
    init_bodies(bodies, nbodies);
    const double dt = 0.01;
    for (int i = 0; i < 10000; i++) {
        update_bodies(bodies, nbodies, dt);
    }
    for (int i = 0; i < nbodies; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f)\n", i, bodies[i].pos.x, bodies[i].pos.y, bodies[i].pos.z, bodies[i].vel.x, bodies[i].vel.y, bodies[i].vel.z);
    }
    return 0;
}