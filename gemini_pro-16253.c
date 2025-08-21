//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)

typedef struct {
    double mass; // Mass (kg)
    double x; // x-coordinate (m)
    double y; // y-coordinate (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, -1.496e11, 0, 30000, 0}, // Earth
        {7.348e22, 1.496e11, 0, -30000, 0}, // Moon
        {1.899e27, 0, 2e11, 0, 120000} // Jupiter
    };
    const int num_planets = sizeof(planets) / sizeof(Planet);

    // Initialize time step
    double dt = 3600; // 1 hour

    // Initialize simulation time
    double t = 0;

    // Run simulation
    while (t < 365.25 * 24 * 3600) {
        // Calculate gravitational forces between planets
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (r * r);
                planets[i].vx += force * dx / r * dt / planets[i].mass;
                planets[i].vy += force * dy / r * dt / planets[i].mass;
                planets[j].vx -= force * dx / r * dt / planets[j].mass;
                planets[j].vy -= force * dy / r * dt / planets[j].mass;
            }
        }

        // Update planet positions and velocities
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Print planet positions
        printf("Time: %f\n", t);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (x, y) = (%f, %f)\n", i, planets[i].x, planets[i].y);
        }

        // Update simulation time
        t += dt;
    }

    return 0;
}