//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant in N*(m^2/kg^2)

typedef struct {
    double mass; // Mass in kg
    double x;    // X coordinate in m
    double y;    // Y coordinate in m
    double vx;   // X velocity in m/s
    double vy;   // Y velocity in m/s
} Planet;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of planets
    const int num_planets = 10;
    Planet planets[num_planets];

    // Initialize the planets
    for (int i = 0; i < num_planets; i++) {
        // Generate random mass between 1e24 and 1e28 kg
        planets[i].mass = 1e24 + (1e28 - 1e24) * (double)rand() / (double)RAND_MAX;

        // Generate random position between -1e12 and 1e12 m
        planets[i].x = -1e12 + (2e12) * (double)rand() / (double)RAND_MAX;
        planets[i].y = -1e12 + (2e12) * (double)rand() / (double)RAND_MAX;

        // Generate random velocity between -100 and 100 m/s
        planets[i].vx = -100 + (200) * (double)rand() / (double)RAND_MAX;
        planets[i].vy = -100 + (200) * (double)rand() / (double)RAND_MAX;
    }

    // Simulate the planets for 10000 time steps
    const double dt = 100; // Time step in seconds
    for (int t = 0; t < 10000; t++) {
        // Calculate the acceleration of each planet
        for (int i = 0; i < num_planets; i++) {
            double ax = 0, ay = 0;
            for (int j = 0; j < num_planets; j++) {
                if (i != j) {
                    double dx = planets[j].x - planets[i].x;
                    double dy = planets[j].y - planets[i].y;
                    double r = sqrt(dx * dx + dy * dy);
                    ax += G * planets[j].mass * dx / (r * r * r);
                    ay += G * planets[j].mass * dy / (r * r * r);
                }
            }
            planets[i].vx += ax * dt;
            planets[i].vy += ay * dt;
        }

        // Update the position of each planet
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Print the positions of the planets
        printf("Time: %d\n", t);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
        }
        printf("\n");
    }

    return 0;
}