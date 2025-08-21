//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 1.0 // Time step (s)
#define MAX_PLANETS 100 // Maximum number of planets

typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

Planet planets[MAX_PLANETS]; // Array of planets

int main() {
    // Initialize the planets
    int num_planets = 3;
    planets[0] = (Planet) {1e24, 0, 0, 0, 0}; // Sun
    planets[1] = (Planet) {5.972e24, 1.5e11, 0, 0, -2.98e3}; // Earth
    planets[2] = (Planet) {1.899e27, 2.4e12, 0, 0, -1.3e3}; // Jupiter

    // Simulate the planetary system
    for (int t = 0; t < 10000; t++) { // Time loop
        // Calculate the gravitational forces on each planet
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                // Calculate the distance between the planets
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate the gravitational force between the planets
                double f = G * planets[i].mass * planets[j].mass / (r * r);

                // Calculate the acceleration on each planet
                double ax = f * dx / r;
                double ay = f * dy / r;

                // Update the velocities of the planets
                planets[i].vx += ax * DT;
                planets[i].vy += ay * DT;
                planets[j].vx -= ax * DT;
                planets[j].vy -= ay * DT;
            }
        }

        // Update the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * DT;
            planets[i].y += planets[i].vy * DT;
        }

        // Print the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
        }
        printf("\n");
    }

    return 0;
}