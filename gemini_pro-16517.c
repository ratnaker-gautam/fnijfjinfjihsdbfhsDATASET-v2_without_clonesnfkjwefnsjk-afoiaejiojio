//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Alan Turing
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
    // Initialize the planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1e11, 0, 0, 0, -2e4, 0}, // Earth
        {7.348e22, -1e11, 0, 0, 0, 2e4, 0}, // Moon
    };

    // Number of planets
    int num_planets = sizeof(planets) / sizeof(Planet);

    // Time step
    double dt = 1e3;

    // Simulation time
    double t = 0;

    // Simulate the gravity
    while (t < 1e8) {
        // Update the positions and velocities of the planets
        for (int i = 0; i < num_planets; i++) {
            // Calculate the acceleration on the planet
            double ax = 0, ay = 0, az = 0;
            for (int j = 0; j < num_planets; j++) {
                if (i == j) continue;
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                ax += G * planets[j].mass * dx / (r*r*r);
                ay += G * planets[j].mass * dy / (r*r*r);
                az += G * planets[j].mass * dz / (r*r*r);
            }

            // Update the velocity
            planets[i].vx += ax * dt;
            planets[i].vy += ay * dt;
            planets[i].vz += az * dt;

            // Update the position
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        // Increment the time
        t += dt;
    }

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%e, %e, %e)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}