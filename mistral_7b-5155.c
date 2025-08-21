//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_BODIES 100
#define WIDTH 80
#define HEIGHT 40

typedef struct {
    double x, y, vx, vy, mass;
    char name[20];
} Body;

void init_bodies(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x = (double) rand() / RAND_MAX * WIDTH;
        bodies[i].y = (double) rand() / RAND_MAX * HEIGHT;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].mass = 1.0 + (double) rand() / RAND_MAX * 2.0;
        sprintf(bodies[i].name, "Body %d", i + 1);
    }
}

void gravity(Body *a, Body *b, double G) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx * dx + dy * dy);

    double force_magnitude = G * a->mass * b->mass / (distance * distance);

    double fx = force_magnitude * dx / distance;
    double fy = force_magnitude * dy / distance;

    a->vx += fx;
    a->vy += fy;
}

void update(Body bodies[], int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;

        for (int j = 0; j < num_bodies; j++) {
            if (i != j) {
                gravity(&bodies[i], &bodies[j], 6.67430e-11);
            }
        }
    }
}

void draw(Body bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("%s: (%5.2f, %5.2f) vx=%5.2f vy=%5.2f\n", bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    srand(time(NULL));

    Body planets[MAX_BODIES];
    int num_planets = 5;

    init_bodies(planets, num_planets);

    clock_t start = clock();

    for (int i = 0; i < 1000; i++) {
        update(planets, num_planets, 0.001);
    }

    draw(planets, num_planets);

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nSimulation completed in %.2f seconds\n", time_taken);

    return 0;
}