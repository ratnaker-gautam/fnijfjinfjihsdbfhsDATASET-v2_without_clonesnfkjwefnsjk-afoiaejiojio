//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y, z, mass;
} Body;

#define N 10

double G = 6.67430e-11; // gravitational constant

Body bodies[N];

void initBodies() {
    for (int i = 0; i < N; i++) {
        bodies[i].x = (i % 2 == 0) ? 5 : -5;
        bodies[i].y = (i % 2 == 0) ? -5 : 5;
        bodies[i].z = 0;
        bodies[i].mass = (i % 2 == 0) ? 1 : 5;
    }
}

void updatePositions(Body *a, Body *b, int i, int j) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double distSquared = dx * dx + dy * dy;
    double force = G * a->mass * b->mass / distSquared;

    double ax = force * dx / distSquared;
    double ay = force * dy / distSquared;

    a->x -= ax;
    a->y -= ay;

    dx = a->x - b->x;
    dy = a->y - b->y;

    b->x -= dx;
    b->y -= dy;
}

int main() {
    initBodies();

    double dt = 0.01;
    int steps = 10000;

    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                if (i != j) {
                    updatePositions(&bodies[i], &bodies[j], i, j);
                }
            }
        }
        if (step % 100 == 0) {
            printf("Step %d:\n", step);
            for (int i = 0; i < N; i++) {
                printf("Body %d: x=%.2f, y=%.2f, z=%.2f\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
            }
            printf("\n");
        }
    }

    return 0;
}