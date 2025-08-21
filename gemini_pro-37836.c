//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass; // Mass of the planet
    double x; // x-coordinate of the planet
    double y; // y-coordinate of the planet
    double vx; // x-component of the planet's velocity
    double vy; // y-component of the planet's velocity
} Planet;

int main() {
    // Initialize the planets
    Planet planets[] = {
        {1.989e30, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 30000}, // Earth
        {6.417e23, 2.28e11, 0, 0, 23000}, // Mars
        {1.899e27, 7.78e11, 0, 0, 13000} // Jupiter
    };

    const int num_planets = sizeof(planets) / sizeof(planets[0]);

    // Simulate the gravity for a number of timesteps
    const double dt = 1000; // Timestep in seconds
    const int num_timesteps = 10000;

    for (int t = 0; t < num_timesteps; t++) {
        // Calculate the force on each planet
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                // Calculate the distance between the planets
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double distance = sqrt(dx * dx + dy * dy);

                // Calculate the force between the planets
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);

                // Calculate the direction of the force
                double angle = atan2(dy, dx);

                // Apply the force to each planet
                planets[i].vx += force * cos(angle) / planets[i].mass * dt;
                planets[i].vy += force * sin(angle) / planets[i].mass * dt;
                planets[j].vx += force * cos(angle) / planets[j].mass * dt;
                planets[j].vy += force * sin(angle) / planets[j].mass * dt;
            }
        }

        // Update the positions of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}