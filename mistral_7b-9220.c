//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct { double x, y, mass; } Body;

void init(Body *bodies, int n, double G) {
    for (int i = 0; i < n; i++) {
        bodies[i].x = (rand() % 100) * 0.01;
        bodies[i].y = (rand() % 100) * 0.01;
        bodies[i].mass = (rand() % 10) + 1;
    }
}

double distance(Body a, Body b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void grav_force(Body *a, Body *b, double G) {
    double dx = a->x - b->x, dy = a->y - b->y;
    double distance_sq = pow(dx, 2) + pow(dy, 2);
    double f = G * a->mass * b->mass / distance_sq;
    a->x -= dx * f / distance_sq;
    a->y -= dy * f / distance_sq;
    b->x += dx * f / distance_sq;
    b->y += dy * f / distance_sq;
}

void simulate(Body *bodies, int n, double G, double dt) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) grav_force(&bodies[i], &bodies[j], G);
        }
    }
    for (int i = 0; i < n; i++) bodies[i].y += dt;
}

int main() {
    srand(time(NULL));
    int n = 10;
    Body planets[n];
    double G = 6.6743 * pow(10, -11);
    double dt = 0.01;

    init(planets, n, G);

    for (int step = 0; step < 10000; step++) {
        simulate(planets, n, G, dt);
    }

    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%lf, %lf)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}