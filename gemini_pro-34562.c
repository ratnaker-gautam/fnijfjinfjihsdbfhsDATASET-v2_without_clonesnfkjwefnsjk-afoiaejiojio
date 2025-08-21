//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

int main() {
    // Create a system of planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e8, 0, 0, 0, 12e3, 0}, // Earth
        {7.348e22, 2.279e8, 0, 0, 0, 9.7e3, 0}, // Mars
    };
    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Run the simulation for 1 year
    const double dt = 3600; // 1 hour in seconds
    for (double t = 0; t < 365*24*3600; t += dt) {
        // Calculate the forces acting on each planet
        for (int i = 0; i < num_planets; i++) {
            planets[i].vx = 0;
            planets[i].vy = 0;
            planets[i].vz = 0;
            for (int j = 0; j < num_planets; j++) {
                if (i == j) {
                    continue;
                }
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double force = G * planets[i].mass * planets[j].mass / (r*r);
                planets[i].vx += force * dx / r;
                planets[i].vy += force * dy / r;
                planets[i].vz += force * dz / r;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i+1, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}