//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N_BODIES 100
#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} body;

double distance(body* a, body* b) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dz = a->z - b->z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

double force(body* a, body* b) {
    double dist = distance(a, b);
    double f = G * a->mass * b->mass / (dist*dist);
    return f;
}

void update_forces(body* bodies) {
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = 0; j < N_BODIES; j++) {
            if (i == j) continue;
            double f = force(&bodies[i], &bodies[j]);
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double dist = distance(&bodies[i], &bodies[j]);
            bodies[i].vx += f * dx / dist;
            bodies[i].vy += f * dy / dist;
            bodies[i].vz += f * dz / dist;
        }
    }
}

void update_positions(body* bodies) {
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
        bodies[i].z += bodies[i].vz;
    }
}

int main() {
    body bodies[N_BODIES];

    // Initialize the bodies randomly
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].mass = 1e24;
        bodies[i].x = (double)rand() / RAND_MAX;
        bodies[i].y = (double)rand() / RAND_MAX;
        bodies[i].z = (double)rand() / RAND_MAX;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
    }

    // Evolve the system for 1000 time steps
    for (int t = 0; t < 1000; t++) {
        update_forces(bodies);
        update_positions(bodies);
    }

    // Print out the final positions of the bodies
    for (int i = 0; i < N_BODIES; i++) {
        printf("Body %d: (%.3f, %.3f, %.3f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}