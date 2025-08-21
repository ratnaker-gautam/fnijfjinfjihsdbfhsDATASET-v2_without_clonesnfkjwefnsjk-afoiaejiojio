//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} Planet;

int main() {
    Planet planet1 = {
        .mass = 1e24,
        .x = 0,
        .y = 0,
        .z = 0
    };

    Planet planet2 = {
        .mass = 1e22,
        .x = 1,
        .y = 0,
        .z = 0
    };

    double dt = 0.01;
    double t = 0;
    double time_limit = 10;

    while (t < time_limit) {
        double ax_1 = G * planet2.mass * (planet2.x - planet1.x) / planet1.mass * dt * dt;
        double ay_1 = G * planet2.mass * (planet2.y - planet1.y) / planet1.mass * dt * dt;
        double az_1 = G * planet2.mass * (planet2.z - planet1.z) / planet1.mass * dt * dt;

        double ax_2 = G * planet1.mass * (planet1.x - planet2.x) / planet2.mass * dt * dt;
        double ay_2 = G * planet1.mass * (planet1.y - planet2.y) / planet2.mass * dt * dt;
        double az_2 = G * planet1.mass * (planet1.z - planet2.z) / planet2.mass * dt * dt;

        planet1.x += ax_1 * dt;
        planet1.y += ay_1 * dt;
        planet1.z += az_1 * dt;

        planet2.x += ax_2 * dt;
        planet2.y += ay_2 * dt;
        planet2.z += az_2 * dt;

        t += dt;
    }

    printf("Position of planet 1 at time %f:", t);
    printf("\n(x, y, z) = (%f, %f, %f)\n", planet1.x, planet1.y, planet1.z);

    printf("Position of planet 2 at time %f:", t);
    printf("\n(x, y, z) = (%f, %f, %f)\n", planet2.x, planet2.y, planet2.z);

    return 0;
}