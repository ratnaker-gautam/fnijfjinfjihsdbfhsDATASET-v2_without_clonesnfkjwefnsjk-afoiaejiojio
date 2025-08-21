//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.496e11, 0, 0, 0, 30000, 0}, // Earth
        {7.348e22, 2.279e11, 0, 0, 0, 24000, 0}, // Venus
        {6.419e23, 7.786e11, 0, 0, 0, 13000, 0}, // Mars
        {1.899e27, 1.427e12, 0, 0, 0, 9000, 0}  // Jupiter
    };

    // Time step
    double dt = 86400; // 1 day

    // Number of time steps
    int nt = 1000;

    // Simulation loop
    for (int i = 0; i < nt; i++) {
        // Calculate the gravitational force between each pair of planets
        for (int j = 0; j < 5; j++) {
            for (int k = j + 1; k < 5; k++) {
                // Calculate the distance between the planets
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the gravitational force
                double F = G * planets[j].mass * planets[k].mass / (r * r);

                // Calculate the acceleration on each planet
                planets[j].vx += F * dx / r / planets[j].mass * dt;
                planets[j].vy += F * dy / r / planets[j].mass * dt;
                planets[j].vz += F * dz / r / planets[j].mass * dt;
                planets[k].vx -= F * dx / r / planets[k].mass * dt;
                planets[k].vy -= F * dy / r / planets[k].mass * dt;
                planets[k].vz -= F * dz / r / planets[k].mass * dt;
            }
        }

        // Update the positions of the planets
        for (int j = 0; j < 5; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }
    }

    // Print the final positions of the planets
    for (int j = 0; j < 5; j++) {
        printf("Planet %d: (%f, %f, %f)\n", j + 1, planets[j].x, planets[j].y, planets[j].z);
    }

    return 0;
}