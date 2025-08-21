//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define MASS_FACTOR 1e-3 // Factor to convert mass to kg

typedef struct {
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
    double mass; // Mass (kg)
} Planet;

void calc_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double force = G * p1->mass * p2->mass / (r*r);

    p1->vx += force * dx / p1->mass / r;
    p1->vy += force * dy / p1->mass / r;
    p1->vz += force * dz / p1->mass / r;
}

int main() {
    // Create an array of planets
    Planet planets[] = {
        {0, 0, 0, 0, 0, 0, 1e24}, // Sun
        {1e11, 0, 0, 0, 30000, 0, 1e23}, // Mercury
        {2e11, 0, 0, 0, 24000, 0, 4.8e24}, // Venus
        {3e11, 0, 0, 0, 23000, 0, 5.9e24}, // Earth
        {4e11, 0, 0, 0, 24000, 0, 1.9e27} // Jupiter
    };

    // Calculate the number of planets
    int num_planets = sizeof(planets) / sizeof(planets[0]);

    // Run the simulation for a number of time steps
    int num_time_steps = 10000;
    double dt = 86400; // 1 day (s)

    for (int t = 0; t < num_time_steps; t++) {
        // Calculate the forces between each pair of planets
        for (int i = 0; i < num_planets; i++) {
            for (int j = i+1; j < num_planets; j++) {
                calc_force(&planets[i], &planets[j]);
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
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i+1, planets[i].x / 1e9, planets[i].y / 1e9, planets[i].z / 1e9);
    }

    return 0;
}