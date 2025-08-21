//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G  6.67408e-11 // Gravitational constant (N m^2 / kg^2)
#define DAY 86400.0 // Seconds in a day
#define YEAR (DAY * 365.25) // Seconds in a year

// Define the planets
typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double z; // Z-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
    double vz; // Z-velocity (m/s)
} Planet;

// Define the solar system
Planet planets[] = {
    // Sun
    {1.989e30, 6.96e8, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    // Mercury
    {3.30e23, 2.44e6, -3.4e10, 0.0, 0.0, 0.0, 24.1, 0.0},
    // Venus
    {4.87e24, 6.05e6, 5.4e10, 0.0, 0.0, 0.0, 21.8, 0.0},
    // Earth
    {5.97e24, 6.37e6, 1.2e11, 0.0, 0.0, 0.0, 29.8, 0.0},
    // Mars
    {6.42e23, 3.39e6, 2.0e11, 0.0, 0.0, 0.0, 24.2, 0.0},
    // Jupiter
    {1.89e27, 7.15e7, -5.2e11, 0.0, 0.0, 0.0, 13.1, 0.0},
    // Saturn
    {5.68e26, 6.03e7, -8.6e11, 0.0, 0.0, 0.0, 9.7, 0.0},
    // Uranus
    {8.68e25, 2.54e7, -1.7e12, 0.0, 0.0, 0.0, 6.8, 0.0},
    // Neptune
    {1.02e26, 2.47e7, -2.6e12, 0.0, 0.0, 0.0, 5.4, 0.0}
};

int main() {
    // Set the initial conditions
    double t = 0.0; // Time (s)
    double dt = DAY / 1000.0; // Time step (s)

    // Main simulation loop
    while (t < YEAR) {
        // Calculate the gravitational force on each planet
        for (int i = 1; i < 9; i++) {
            for (int j = i + 1; j < 9; j++) {
                // Calculate the distance between the planets
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the gravitational force
                double f = G * planets[i].mass * planets[j].mass / (r * r);

                // Calculate the acceleration on each planet
                planets[i].vx += f * dx / r / planets[i].mass * dt;
                planets[i].vy += f * dy / r / planets[i].mass * dt;
                planets[i].vz += f * dz / r / planets[i].mass * dt;
                planets[j].vx -= f * dx / r / planets[j].mass * dt;
                planets[j].vy -= f * dy / r / planets[j].mass * dt;
                planets[j].vz -= f * dz / r / planets[j].mass * dt;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 1; i < 9; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        // Print the positions of the planets
        printf("Positions of the planets at time t = %f years:\n", t / YEAR);
        for (int i = 1; i < 9; i++) {
            printf("Planet %d: (%.2f, %.2f, %.2f) AU\n", i, planets[i].x / 1.5e11, planets[i].y / 1.5e11, planets[i].z / 1.5e11);
        }

        // Update the time
        t += dt;
    }

    return 0;
}