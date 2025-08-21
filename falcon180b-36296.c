//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_BODIES 10
#define G 6.674e-11

typedef struct {
    double x, y, z, mass;
} Body;

void init_bodies(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = (double)i * 2 * M_PI / NUM_BODIES;
        bodies[i].y = 0;
        bodies[i].z = 0;
        bodies[i].mass = 1;
    }
}

void advance_time(Body bodies[NUM_BODIES], double dt) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force_x = G * bodies[i].mass * bodies[j].mass * dx / r / r;
                double force_y = G * bodies[i].mass * bodies[j].mass * dy / r / r;
                double force_z = G * bodies[i].mass * bodies[j].mass * dz / r / r;
                bodies[i].x += force_x * dt;
                bodies[i].y += force_y * dt;
                bodies[i].z += force_z * dt;
            }
        }
    }
}

void print_bodies(Body bodies[NUM_BODIES]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    Body bodies[NUM_BODIES];
    init_bodies(bodies);
    double dt = 0.01;
    int num_steps = 1000;

    for (int i = 0; i < num_steps; i++) {
        advance_time(bodies, dt);
        print_bodies(bodies);
    }

    return 0;
}