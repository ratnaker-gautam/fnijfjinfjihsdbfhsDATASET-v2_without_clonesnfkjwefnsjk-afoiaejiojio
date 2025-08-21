//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 3
#define STAR_MASS 1.0
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    double x, y, vx, vy, mass;
} Planet;

void update_positions(Planet *planets, double dt) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        double total_x = 0.0, total_y = 0.0, sum_mass = 0.0;
        for (int j = 0; j < NUM_PLANETS; ++j) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double distance = sqrt(dx * dx + dy * dy);
                total_x += (G * planets[j].mass * dx / distance);
                total_y += (G * planets[j].mass * dy / distance);
                sum_mass += planets[j].mass;
            }
        }
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].vx += total_x / sum_mass;
        planets[i].vy += total_y / sum_mass;
    }
}

int main() {
    srand(time(NULL));

    Planet planets[NUM_PLANETS];

    // Initialize planets with random positions, velocities and masses
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].x = rand() % 1000 + 500;
        planets[i].y = rand() % 1000 + 500;
        planets[i].vx = (rand() % 50 + 50) * 0.01;
        planets[i].vy = (rand() % 50 + 50) * 0.01;
        planets[i].mass = (rand() % 10 + 5) * 0.01;
    }

    for (int i = 0; i < 100000; ++i) {
        double dt = 0.001; // Time step
        update_positions(planets, dt);
    }

    // Print final positions of planets
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf("Planet %d: x = %lf, y = %lf\n", i + 1, planets[i].x, planets[i].y);
    }

    return 0;
}