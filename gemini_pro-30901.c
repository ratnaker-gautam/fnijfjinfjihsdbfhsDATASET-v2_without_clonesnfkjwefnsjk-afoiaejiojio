//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1.0 // Time step (s)

struct planet {
    double mass; // Mass (kg)
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
};

int main() {
    // Initialize the planets
    struct planet planets[] = {
        {1.989e30, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, -5.79e10, 0, 0, 0, 1221.8}, // Earth
        {1.899e27, 1.5e11, 0, 0, 0, -449.7}, // Jupiter
        {0.568e27, 2.4e11, 0, 0, 0, -332.6}, // Saturn
        {8.68e25, 3.9e11, 0, 0, 0, -166.8}, // Uranus
        {1.02e26, 5.6e11, 0, 0, 0, -93.0}, // Neptune
    };
    const int num_planets = sizeof(planets) / sizeof(planets[0]);

    // Simulate the planets' motion for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational force on each planet
        for (int j = 0; j < num_planets; j++) {
            for (int k = j + 1; k < num_planets; k++) {
                // Calculate the distance between the planets
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double dr = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the gravitational force
                double F = G * planets[j].mass * planets[k].mass / (dr * dr);

                // Add the force to the planets' accelerations
                planets[j].vx += F * dx / dr / planets[j].mass;
                planets[j].vy += F * dy / dr / planets[j].mass;
                planets[j].vz += F * dz / dr / planets[j].mass;
                planets[k].vx -= F * dx / dr / planets[k].mass;
                planets[k].vy -= F * dy / dr / planets[k].mass;
                planets[k].vz -= F * dz / dr / planets[k].mass;
            }
        }

        // Update the planets' positions and velocities
        for (int j = 0; j < num_planets; j++) {
            planets[j].x += planets[j].vx * DT;
            planets[j].y += planets[j].vy * DT;
            planets[j].z += planets[j].vz * DT;
        }
    }

    // Print the planets' final positions
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2lf, %.2lf, %.2lf)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}