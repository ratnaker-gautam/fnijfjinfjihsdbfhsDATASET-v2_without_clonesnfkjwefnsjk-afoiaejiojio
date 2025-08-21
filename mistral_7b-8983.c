//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_BODIES 10
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    double x, y, vx, vy, mass;
} Body;

void init_bodies(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x = (double) rand() / RAND_MAX * 100;
        bodies[i].y = (double) rand() / RAND_MAX * 100;
        bodies[i].vx = (double) rand() / RAND_MAX * 2 - 1;
        bodies[i].vy = (double) rand() / RAND_MAX * 2 - 1;
        bodies[i].mass = 1 + (double) rand() / RAND_MAX * 10;
    }
}

void update(Body *a, Body *b) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dist = sqrt(dx * dx + dy * dy);

    double f = G * a->mass * b->mass / (dist * dist);

    double ax = f * dx / dist;
    double ay = f * dy / dist;

    a->vx += ax;
    a->vy += ay;
}

void simulate(Body bodies[], int num_bodies, int num_steps) {
    srand(time(NULL));

    for (int i = 0; i < num_steps; i++) {
        for (int j = 0; j < num_bodies; j++) {
            for (int k = j + 1; k < num_bodies; k++) {
                update(&bodies[j], &bodies[k]);
                update(&bodies[k], &bodies[j]);
            }
        }

        for (int i = 0; i < num_bodies; i++) {
            bodies[i].x += bodies[i].vx;
            bodies[i].y += bodies[i].vy;
        }

        printf("Step %d:\n", i + 1);
        for (int i = 0; i < num_bodies; i++) {
            printf("Body %d: (%.2f, %.2f) v=(%.2f, %.2f)\n", i + 1, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
        }
        printf("\n");
    }
}

int main() {
    Body bodies[MAX_BODIES];

    int num_bodies = 5;
    int num_steps = 100;

    init_bodies(bodies, num_bodies);
    simulate(bodies, num_bodies, num_steps);

    return 0;
}