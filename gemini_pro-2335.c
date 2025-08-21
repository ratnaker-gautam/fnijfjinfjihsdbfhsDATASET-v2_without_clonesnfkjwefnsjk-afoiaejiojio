//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PLANETS 10
#define STEPS 1000

typedef struct {
    double mass;
    double x, y, z; // position
    double dx, dy, dz; // velocity
} planet_t;

void init_planets(planet_t *planets) {
    for (int i = 0; i < PLANETS; i++) {
        planets[i].mass = 1.0;
        planets[i].x = (double)i;
        planets[i].y = 0.0;
        planets[i].z = 0.0;
        planets[i].dx = 0.0;
        planets[i].dy = 0.0;
        planets[i].dz = 0.0;
    }
}

void gravity(planet_t *planets) {
    for (int i = 0; i < PLANETS; i++) {
        for (int j = i + 1; j < PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double dist = sqrt(dx * dx + dy * dy + dz * dz);
            double force = (6.674e-11 * planets[i].mass * planets[j].mass) / (dist * dist);
            double fdx = force * dx / dist;
            double fdy = force * dy / dist;
            double fdz = force * dz / dist;
            planets[i].dx += fdx / planets[i].mass;
            planets[i].dy += fdy / planets[i].mass;
            planets[i].dz += fdz / planets[i].mass;
            planets[j].dx -= fdx / planets[j].mass;
            planets[j].dy -= fdy / planets[j].mass;
            planets[j].dz -= fdz / planets[j].mass;
        }
    }
}

void move_planets(planet_t *planets) {
    for (int i = 0; i < PLANETS; i++) {
        planets[i].x += planets[i].dx;
        planets[i].y += planets[i].dy;
        planets[i].z += planets[i].dz;
    }
}

int main() {
    planet_t planets[PLANETS];
    init_planets(planets);
    for (int i = 0; i < STEPS; i++) {
        gravity(planets);
        move_planets(planets);
    }
    for (int i = 0; i < PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
    return 0;
}