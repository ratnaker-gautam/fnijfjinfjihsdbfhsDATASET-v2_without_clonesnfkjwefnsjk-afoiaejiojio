//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters^3 / (kilograms * seconds^2)
#define G 6.674e-11

// Define the time step in seconds
#define DT 1000

// Define the number of planets in the simulation
#define NUM_PLANETS 3

// Define the initial positions and velocities of the planets
double planets[NUM_PLANETS][6] = {
    {0, 0, 0, 0, 0, 0}, // Sun
    {5e10, 0, 0, 0, 2e4, 0}, // Mercury
    {1e11, 0, 0, 0, 1e4, 0} // Earth
};

int main() {
    // Run the simulation for a specified number of time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the gravitational force between each pair of planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            for (int k = j + 1; k < NUM_PLANETS; k++) {
                // Calculate the distance between the two planets
                double dx = planets[j][0] - planets[k][0];
                double dy = planets[j][1] - planets[k][1];
                double dz = planets[j][2] - planets[k][2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the gravitational force between the two planets
                double f = G * planets[j][3] * planets[k][3] / (r * r);

                // Calculate the acceleration of each planet due to the gravitational force
                planets[j][3] += f * dx / r;
                planets[j][4] += f * dy / r;
                planets[j][5] += f * dz / r;
                planets[k][3] -= f * dx / r;
                planets[k][4] -= f * dy / r;
                planets[k][5] -= f * dz / r;
            }
        }

        // Update the positions and velocities of the planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            planets[j][0] += planets[j][3] * DT;
            planets[j][1] += planets[j][4] * DT;
            planets[j][2] += planets[j][5] * DT;
        }

        // Print the positions of the planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            printf("Planet %d: (%f, %f, %f)\n", j, planets[j][0], planets[j][1], planets[j][2]);
        }
    }

    return 0;
}