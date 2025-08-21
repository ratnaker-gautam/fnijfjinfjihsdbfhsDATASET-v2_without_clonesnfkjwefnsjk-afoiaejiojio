//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
typedef struct {
    double x, y, mass;
} Body;

void init_bodies(Body *bodies, int n) {
    int i;
    for (i = 0; i < n; ++i) {
        bodies[i].x = drand48() * 100.0;
        bodies[i].y = drand48() * 100.0;
        bodies[i].mass = 1.0 + drand48() * 5.0;
    }
}

void gravity(Body *a, Body *b, double G) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dist_sq = dx * dx + dy * dy;

    if (dist_sq > 0.0) {
        double dist = sqrt(dist_sq);
        double force_mag = G * a->mass * b->mass / dist_sq;
        double fx = (dx / dist) * force_mag;
        double fy = (dy / dist) * force_mag;

        a->x -= fx;
        a->y -= fy;
        b->x += fx;
        b->y += fy;
    }
}

void simulate(Body *bodies, int n, double G, double dt) {
    int i, j;
    for (i = 0; i < n; ++i) {
        for (j = i + 1; j < n; ++j) {
            gravity(&bodies[i], &bodies[j], G);
        }
    }

    for (i = 0; i < n; ++i) {
        bodies[i].y += bodies[i].mass * dt;
    }
}

int main() {
    Body solar_system[N];
    srand48(time(NULL));

    double G = 6.67430e-11;
    double dt = 0.01;

    init_bodies(solar_system, N);

    for (int steps = 0; steps < 100000; ++steps) {
        simulate(solar_system, N, G, dt);
        // print something here, or save data, etc.
    }

    return 0;
}