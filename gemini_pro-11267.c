//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant

typedef struct {
    double mass; // Mass in kilograms
    double x, y, z; // Position in meters
    double vx, vy, vz; // Velocity in meters per second
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0, 0}, // Earth
        {1e25, 1e11, 0, 0, 0, 1e4}, // Mars
        {1e26, 2e11, 0, 0, 0, 2e4}, // Jupiter
    };

    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Simulate the gravity for 10 seconds
    const double dt = 1;
    for (double t = 0; t < 10; t += dt) {
        // Calculate the forces on each planet
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * planets[i].mass * planets[j].mass / (r * r);
                double fx = force * dx / r;
                double fy = force * dy / r;
                double fz = force * dz / r;
                planets[i].vx -= fx / planets[i].mass * dt;
                planets[i].vy -= fy / planets[i].mass * dt;
                planets[i].vz -= fz / planets[i].mass * dt;
                planets[j].vx += fx / planets[j].mass * dt;
                planets[j].vy += fy / planets[j].mass * dt;
                planets[j].vz += fz / planets[j].mass * dt;
            }
        }

        // Update the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        // Print the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
        }

        printf("\n");
    }

    return 0;
}