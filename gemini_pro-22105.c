//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11
#define EPSILON 1e-6
#define NUM_PLANETS 10

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} planet;

void initialize_planets(planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (double)rand() / RAND_MAX;
        planets[i].y = (double)rand() / RAND_MAX;
        planets[i].vx = 0.0;
        planets[i].vy = 0.0;
    }
}

void calculate_forces(planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx = 0.0;
        planets[i].vy = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) {
                continue;
            }
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double r2 = dx * dx + dy * dy;
            double f = G * planets[i].mass * planets[j].mass / r2;
            planets[i].vx += f * dx / sqrt(r2);
            planets[i].vy += f * dy / sqrt(r2);
        }
    }
}

void update_positions(planet *planets, double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

int main() {
    planet planets[NUM_PLANETS];
    initialize_planets(planets);

    double t = 0.0;
    double dt = 0.001;
    while (t < 1000.0) {
        calculate_forces(planets);
        update_positions(planets, dt);
        t += dt;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}