//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define NUM_PLANETS 5

typedef struct {
    double x, y, mass, vx, vy;
} Planet;

void update_velocities(Planet planets[], double gravity_constant) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double sum_force_x = 0.0, sum_force_y = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force_magnitude = gravity_constant * planets[i].mass * planets[j].mass / (distance * distance);
                sum_force_x += (dx / distance) * force_magnitude;
                sum_force_y += (dy / distance) * force_magnitude;
            }
        }
        planets[i].vx += sum_force_x / NUM_PLANETS;
        planets[i].vy += sum_force_y / NUM_PLANETS;
    }
}

void update_positions(Planet planets[], double time_step) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * time_step;
        planets[i].y += planets[i].vy * time_step;
    }
}

void print_planets(Planet planets[]) {
    printf("Planet positions and velocities:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f) vx: %.2f, vy: %.2f\n", i + 1, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    double gravity_constant = 6.67430e-11; // m³/(kg*s²)
    double time_step = 0.01; // seconds

    // Initialize planets with random positions and masses
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = (double)rand() / RAND_MAX * 1000;
        planets[i].y = (double)rand() / RAND_MAX * 1000;
        planets[i].mass = (double)rand() / RAND_MAX * 10 + 1; // kg
        planets[i].vx = 0;
        planets[i].vy = 0;
    }

    for (int step = 0; step < 100000; step++) {
        update_velocities(planets, gravity_constant);
        update_positions(planets, time_step);
    }

    print_planets(planets);

    return 0;
}