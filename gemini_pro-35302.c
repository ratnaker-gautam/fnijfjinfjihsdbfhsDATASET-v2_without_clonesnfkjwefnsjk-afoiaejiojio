//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

int main() {
    // Create the planets
    Planet planets[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0},
        {0.1, 1.0, 0.0, 0.0, 0.0},
        {0.01, 2.0, 0.0, 0.0, 0.0},
        {0.001, 3.0, 0.0, 0.0, 0.0},
        {0.0001, 4.0, 0.0, 0.0, 0.0},
    };

    // Set the simulation parameters
    double G = 6.674e-11;
    double dt = 0.001;
    int num_steps = 10000;

    // Simulate the gravity
    for (int i = 0; i < num_steps; i++) {
        // Calculate the forces on each planet
        for (int j = 0; j < 5; j++) {
            for (int k = j + 1; k < 5; k++) {
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * planets[j].mass * planets[k].mass / (r * r);
                planets[j].vx -= force * dx / r * dt;
                planets[j].vy -= force * dy / r * dt;
                planets[k].vx += force * dx / r * dt;
                planets[k].vy += force * dy / r * dt;
            }
        }

        // Update the positions of the planets
        for (int j = 0; j < 5; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
        }
    }

    // Print the final positions of the planets
    for (int j = 0; j < 5; j++) {
        printf("Planet %d: (%lf, %lf)\n", j + 1, planets[j].x, planets[j].y);
    }

    return 0;
}