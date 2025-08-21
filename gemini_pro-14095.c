//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N(m/kg)^2
#define DT 1000 // Time step in seconds

struct planet {
    double m;       // Mass in kilograms
    double x, y, z; // Position in meters
    double vx, vy, vz; // Velocity in meters per second
};

int main() {
    // Create the planets
    struct planet planets[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 0, 30000, 0}, // Earth
        {7.348e22, 2.3e11, 0, 0, 0, 25000, 0}, // Moon
        {1.899e27, -1.5e12, 0, 0, 0, -20000, 0}, // Jupiter
        {5.685e26, -2.3e12, 0, 0, 0, -15000, 0} // Saturn
    };

    int n_planets = sizeof(planets) / sizeof(planets[0]);

    // Simulate the gravity
    for (int t = 0; t < 100000; t++) {
        // Calculate the forces on each planet
        for (int i = 0; i < n_planets; i++) {
            for (int j = i + 1; j < n_planets; j++) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;

                double r = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * planets[i].m * planets[j].m / r / r;

                planets[i].vx += force * dx / r * DT;
                planets[i].vy += force * dy / r * DT;
                planets[i].vz += force * dz / r * DT;

                planets[j].vx -= force * dx / r * DT;
                planets[j].vy -= force * dy / r * DT;
                planets[j].vz -= force * dz / r * DT;
            }
        }

        // Update the positions of the planets
        for (int i = 0; i < n_planets; i++) {
            planets[i].x += planets[i].vx * DT;
            planets[i].y += planets[i].vy * DT;
            planets[i].z += planets[i].vz * DT;
        }

        // Print the positions of the planets
        for (int i = 0; i < n_planets; i++) {
            printf("%d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
        }
    }

    return 0;
}