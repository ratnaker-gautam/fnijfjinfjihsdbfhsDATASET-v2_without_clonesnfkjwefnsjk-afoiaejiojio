//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)

typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

int main() {
    // Create the planets
    Planet planets[] = {
        { 1.989e30, 0, 0, 0, 0 }, // Sun
        { 5.972e24, 1.5e11, 0, 0, 29780 }, // Earth
        { 7.348e22, 2.2e11, 0, 0, 24070 }, // Venus
        { 1.899e27, 7.7e11, 0, 0, 13070 }, // Mars
        { 5.685e26, 1.4e12, 0, 0, 9670 }, // Jupiter
        { 8.683e25, 2.8e12, 0, 0, 6830 }, // Saturn
        { 1.084e24, 4.5e12, 0, 0, 5430 }, // Uranus
        { 1.274e22, 5.9e12, 0, 0, 4710 } // Neptune
    };

    // Initialize the simulation
    int num_planets = sizeof(planets) / sizeof(planets[0]);
    double dt = 3600; // Timestep (s)
    double t = 0; // Time (s)

    // Main simulation loop
    while (t < 31557600) { // Simulate for 1 Earth year
        // Calculate the forces on each planet
        for (int i = 0; i < num_planets; i++) {
            for (int j = 0; j < num_planets; j++) {
                if (i == j) {
                    continue;
                }

                // Calculate the distance between the planets
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate the force between the planets
                double f = G * planets[i].mass * planets[j].mass / (r * r);

                // Calculate the direction of the force
                double theta = atan2(dy, dx);

                // Apply the force to the first planet
                planets[i].vx += f * cos(theta) / planets[i].mass * dt;
                planets[i].vy += f * sin(theta) / planets[i].mass * dt;

                // Apply the force to the second planet
                planets[j].vx -= f * cos(theta) / planets[j].mass * dt;
                planets[j].vy -= f * sin(theta) / planets[j].mass * dt;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Print the positions of the planets
        printf("Time: %f s\n", t);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
        }

        // Update the time
        t += dt;
    }

    return 0;
}