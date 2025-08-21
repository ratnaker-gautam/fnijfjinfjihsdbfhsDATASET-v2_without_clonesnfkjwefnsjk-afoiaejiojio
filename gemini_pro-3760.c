//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 / kg^2

typedef struct {
    double mass; // Mass in kg
    double x; // Position in x-direction in m
    double y; // Position in y-direction in m
    double vx; // Velocity in x-direction in m/s
    double vy; // Velocity in y-direction in m/s
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 30000}, // Earth
        {1.899e27, -2.4e12, 0, 0, 24000}, // Jupiter
        {5.684e26, -6.2e11, 0, 0, 20000}, // Saturn
        {8.681e25, -1.3e12, 0, 0, 15000}, // Uranus
        {1.024e26, -2.7e12, 0, 0, 12000} // Neptune
    };
    const int num_planets = sizeof(planets) / sizeof(planets[0]);

    // Set up simulation parameters
    const double dt = 3600; // Timestep in seconds
    const int num_steps = 10000; // Number of timesteps

    // Run simulation
    for (int i = 0; i < num_steps; i++) {
        // Calculate gravitational forces
        for (int j = 0; j < num_planets; j++) {
            for (int k = j + 1; k < num_planets; k++) {
                double dx = planets[k].x - planets[j].x;
                double dy = planets[k].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * planets[j].mass * planets[k].mass / (r * r);
                double theta = atan2(dy, dx);
                planets[j].vx -= force * cos(theta) / planets[j].mass * dt;
                planets[j].vy -= force * sin(theta) / planets[j].mass * dt;
                planets[k].vx += force * cos(theta) / planets[k].mass * dt;
                planets[k].vy += force * sin(theta) / planets[k].mass * dt;
            }
        }

        // Update positions and velocities
        for (int j = 0; j < num_planets; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
        }
    }

    // Print results
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f) m\n", i + 1, planets[i].x, planets[i].y);
    }

    return 0;
}