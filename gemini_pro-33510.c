//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass and radius of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the number of planets
#define NUM_PLANETS 10

// Define the planet struct
typedef struct {
    double mass; // kg
    double radius; // m
    double x; // m
    double y; // m
    double z; // m
    double vx; // m/s
    double vy; // m/s
    double vz; // m/s
} Planet;

// Initialize the planets
Planet planets[] = {
    {1.0e24, 1.0e6, 0.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 1.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 2.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 3.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 4.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 5.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 6.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 7.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 8.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3},
    {1.0e24, 1.0e6, 9.0e6, 0.0e6, 0.0e6, 0.0e3, 0.0e3, 0.0e3}
};

// Update the positions and velocities of the planets
void update_planets(Planet planets[], int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        // Calculate the net force on the planet
        double fx = 0.0;
        double fy = 0.0;
        double fz = 0.0;
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                // Calculate the distance between the two planets
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the force between the two planets
                double f = G * planets[i].mass * planets[j].mass / (r * r);

                // Add the force to the net force
                fx += f * dx / r;
                fy += f * dy / r;
                fz += f * dz / r;
            }
        }

        // Update the planet's position
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;

        // Update the planet's velocity
        planets[i].vx += fx / planets[i].mass * dt;
        planets[i].vy += fy / planets[i].mass * dt;
        planets[i].vz += fz / planets[i].mass * dt;
    }
}

// Main function
int main() {
    // Initialize the simulation parameters
    double dt = 1.0; // s
    double t = 0.0; // s

    // Run the simulation
    while (t < 10000.0) {
        // Update the planets
        update_planets(planets, NUM_PLANETS, dt);

        // Print the positions of the planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("Planet %d: x = %.2e m, y = %.2e m, z = %.2e m\n", i, planets[i].x, planets[i].y, planets[i].z);
        }

        // Update the time
        t += dt;
    }

    return 0;
}