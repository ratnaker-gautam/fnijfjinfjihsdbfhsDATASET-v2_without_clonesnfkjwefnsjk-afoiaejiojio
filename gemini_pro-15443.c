//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.674e-11  // Gravitational constant

typedef struct planet {
    double mass;     // Mass in kg
    double radius;  // Radius in m
    double x;       // X-coordinate in m
    double y;       // Y-coordinate in m
    double vx;      // X-velocity in m/s
    double vy;      // Y-velocity in m/s
} planet;

int main() {
    // Create an array of planets
    planet planets[] = {
        {5.972e24, 6.371e6, 0.0, 0.0, 0.0, 0.0},  // Earth
        {1.899e27, 6.991e8, 0.0, 1.5e11, 0.0, 30000.0},  // Sun
        {7.348e22, 1.738e6, 3.844e8, 0.0, 12000.0, 0.0},  // Moon
        {1.898e24, 6.052e6, -3.844e8, 0.0, 0.0, -12000.0}  // Mars
    };

    // Number of planets
    int num_planets = sizeof(planets) / sizeof(planet);

    // Time step
    double dt = 600; // seconds

    // Simulation time
    double time = 0.0;

    // Main simulation loop
    while (time < 1e9) {
        // Calculate the gravitational force between each pair of planets
        for (int i = 0; i < num_planets - 1; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                // Calculate the distance between the planets
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double distance = sqrt(dx * dx + dy * dy);

                // Calculate the gravitational force
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);

                // Calculate the acceleration on each planet
                planets[i].vx -= force * dx / distance / planets[i].mass * dt;
                planets[i].vy -= force * dy / distance / planets[i].mass * dt;
                planets[j].vx += force * dx / distance / planets[j].mass * dt;
                planets[j].vy += force * dy / distance / planets[j].mass * dt;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Print the positions of the planets
        printf("Time: %.2f years\n", time / 3.156e7);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x / 1e9, planets[i].y / 1e9);
        }
        printf("\n");

        // Update the time
        time += dt;
    }

    return 0;
}