//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct { double x, y, vx, vy, mass; } body_t;

#define NBODIES 6

body_t planets[NBODIES] = {
    { 0, 0, 0, 0, 5.97e24 }, // Sun
    { 1.496e11, 0, 0, 2.9783e4, 5.97e24 }, // Mercury
    { 4.603e11, 0, 4.786e4, 0, 5.97e24 }, // Venus
    { 7.483e11, 0, 3.569e4, 1.082e4, 4.87e24 }, // Earth
    { 1.022e13, 0, 2.969e4, 1.018e5, 4.87e24 }, // Mars
    { 1.496e14, 2.969e11, 1.416e4, 1.467e5, 1.024e24 } // Jupiter
};

void verlet_integrator(body_t *bodies, int steps, double dt) {
    int i, j;
    body_t temp;

    for (i = 0; i < steps; ++i) {
        for (j = 0; j < NBODIES; ++j) {
            double fx = 0, fy = 0;
            for (int k = 0; k < NBODIES; ++k) {
                if (k != j) {
                    double dx = planets[j].x - planets[k].x;
                    double dy = planets[j].y - planets[k].y;
                    double r = sqrt(dx * dx + dy * dy);
                    double force = planets[j].mass * planets[k].mass / (r * r);
                    fx += (dx < 0) ? -force : force;
                    fy += (dy < 0) ? -force : force;
                }
            }

            temp = planets[j];
            planets[j].x += temp.vx * dt + 0.5 * fx * dt * dt;
            planets[j].y += temp.vy * dt + 0.5 * fy * dt * dt;
            planets[j].vx += fx * dt;
            planets[j].vy += fy * dt;
        }
    }
}

int main() {
    srand(time(NULL));

    double dt = 86400.0; // One day in seconds
    double steps = 365 * 24 * 30; // Run for one year

    verlet_integrator(planets, (int)steps, dt);

    printf("Final positions of planets:\n");
    for (int i = 0; i < NBODIES; ++i)
        printf("%d: (%lf, %lf)\n", i + 1, planets[i].x, planets[i].y);

    return 0;
}