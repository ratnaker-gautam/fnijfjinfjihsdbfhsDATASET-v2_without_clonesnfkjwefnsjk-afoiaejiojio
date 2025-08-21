//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define dt 0.005     // Time step

typedef struct {
    double x;       // Position
    double y;
    double vx;      // Velocity
    double vy;
    double m;       // Mass
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {0, 0, 0, 0, 1e30}, // Sun
        {1e11, 0, 0, -3e4, 5e24}, // Mercury
        {2e11, 0, 0, -2e4, 4.8e24}, // Venus
        {3e11, 0, 0, -1e4, 5.9e24}, // Earth
        {4e11, 0, 0, -3e3, 1.9e27}, // Jupiter
        {5e11, 0, 0, -2e3, 5.7e26}, // Saturn
        {6e11, 0, 0, -1e3, 8.7e25}, // Uranus
        {7e11, 0, 0, -5e2, 1e26}, // Neptune
    };

    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Simulation loop
    for (int i = 0; ; i++) {
        // Calculate gravitational forces
        for (int j = 0; j < num_planets; j++) {
            for (int k = 0; k < num_planets; k++) {
                if (j == k) continue;

                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double r = sqrt(dx * dx + dy * dy);

                double force = G * planets[j].m * planets[k].m / (r * r);

                planets[j].vx += force * dx / r * dt;
                planets[j].vy += force * dy / r * dt;
            }
        }

        // Update positions and velocities
        for (int j = 0; j < num_planets; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
        }

        // Plot the planets
        system("clear");
        for (int j = 0; j < num_planets; j++) {
            printf(" %c ", "SMVEEJUSN"[j]);
        }
        printf("\n");
        for (int j = 0; j < num_planets; j++) {
            printf(" %f ", planets[j].x / 1e11);
        }
        printf("\n");
    }

    return 0;
}