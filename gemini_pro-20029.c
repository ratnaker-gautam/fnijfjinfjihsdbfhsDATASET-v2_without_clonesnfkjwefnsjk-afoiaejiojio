//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

int main() {
    // Define the planets in the simulation.
    Planet planets[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {0.000003, 57.91e9, 0.0, 0.0, 30000.0}, // Mercury
        {0.00005972, 108.2e9, 0.0, 0.0, 29780.0}, // Venus
        {0.000003224, 149.6e9, 0.0, 0.0, 24000.0}, // Earth
        {0.00000006417, 227.9e9, 0.0, 0.0, 13000.0}, // Mars
        {0.0000004869, 778.6e9, 0.0, 0.0, 9600.0}, // Jupiter
        {0.0000005685, 1433.5e9, 0.0, 0.0, 6400.0}, // Saturn
        {0.000001346, 2872.5e9, 0.0, 0.0, 5400.0}, // Uranus
        {0.0000008683, 4495.1e9, 0.0, 0.0, 4700.0} // Neptune
    };

    // Define the simulation parameters.
    const double dt = 600.0; // Time step in seconds
    const double G = 6.67408e-11; // Gravitational constant in m^3 kg^-1 s^-2

    // Run the simulation for a specified number of time steps.
    for (int i = 0; i < 10000; i++) {
        // Calculate the gravitational force on each planet.
        for (int j = 0; j < sizeof(planets) / sizeof(Planet); j++) {
            for (int k = j + 1; k < sizeof(planets) / sizeof(Planet); k++) {
                // Calculate the distance between the two planets.
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double distance = sqrt(dx * dx + dy * dy);

                // Calculate the gravitational force between the two planets.
                double force = G * planets[j].mass * planets[k].mass / (distance * distance);

                // Calculate the acceleration on each planet due to the other planet.
                double ax = force * dx / distance;
                double ay = force * dy / distance;

                // Update the velocity of each planet.
                planets[j].vx += ax * dt;
                planets[j].vy += ay * dt;
                planets[k].vx -= ax * dt;
                planets[k].vy -= ay * dt;
            }
        }

        // Update the position of each planet.
        for (int j = 0; j < sizeof(planets) / sizeof(Planet); j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
        }
    }

    // Print the final positions of the planets.
    for (int j = 0; j < sizeof(planets) / sizeof(Planet); j++) {
        printf("Planet %d: (%f, %f)\n", j, planets[j].x, planets[j].y);
    }

    return 0;
}