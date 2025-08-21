//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        {1.989e30, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 0, 1.5e11, 0, 1.2e4, 0}, // Earth
        {7.348e22, 0, 3e11, 0, 1.1e4, 0}, // Mars
        {1.898e27, 6.3e10, 0, 0, 0, 1.2e4}, // Venus
        {5.684e26, -6.3e10, 0, 0, 0, -1.2e4}, // Mercury
    };

    // Set the timestep
    double dt = 1e4;

    // Run the simulation for 10 years
    for (int i = 0; i < 10 * 365; i++) {
        // Calculate the gravitational force on each planet
        for (int j = 0; j < 5; j++) {
            for (int k = j + 1; k < 5; k++) {
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double dz = planets[k].z - planets[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * planets[j].mass * planets[k].mass / r;

                // Update the force on each planet
                planets[j].vx += f * dx / r;
                planets[j].vy += f * dy / r;
                planets[j].vz += f * dz / r;
                planets[k].vx -= f * dx / r;
                planets[k].vy -= f * dy / r;
                planets[k].vz -= f * dz / r;
            }
        }

        // Update the position of each planet
        for (int j = 0; j < 5; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }

        // Print the position of each planet
        for (int j = 0; j < 5; j++) {
            printf("Planet %d: (%f, %f, %f)\n", j, planets[j].x, planets[j].y, planets[j].z);
        }
    }

    return 0;
}