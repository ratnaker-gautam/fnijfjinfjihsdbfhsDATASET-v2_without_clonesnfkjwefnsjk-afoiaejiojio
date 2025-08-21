//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the planet structure
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

// Define the gravitational constant
const double G = 6.674e-11;

// Initialize the planets
Planet planets[] = {
    {1e30, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 5e10, 0, 0, 0, 12e3, 0}, // Mercury
    {1e25, 1e11, 0, 0, 0, 29e3, 0}, // Venus
    {5.972e24, 1.5e11, 0, 0, 0, 30e3, 0}, // Earth
    {6.417e23, 2e11, 0, 0, 0, 24e3, 0}, // Mars
    {1.899e27, 7.5e11, 0, 0, 0, 13e3, 0}, // Jupiter
    {5.685e26, 1.5e12, 0, 0, 0, 10e3, 0}, // Saturn
    {8.683e25, 2.5e12, 0, 0, 0, 7e3, 0}, // Uranus
    {1e25, 3.5e12, 0, 0, 0, 5e3, 0} // Neptune
};

// Define the number of planets
const int numPlanets = sizeof(planets) / sizeof(Planet);

// Define the time step
const double dt = 3600; // 1 hour

// Define the simulation time
const double tmax = 365 * 24 * 3600; // 1 year

// Update the positions and velocities of the planets
void updatePlanets() {
    for (int i = 0; i < numPlanets; i++) {
        // Calculate the net force on the planet
        double fx = 0, fy = 0, fz = 0;
        for (int j = 0; j < numPlanets; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r * r);
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }

        // Update the planet's velocity
        planets[i].vx += fx / planets[i].mass * dt;
        planets[i].vy += fy / planets[i].mass * dt;
        planets[i].vz += fz / planets[i].mass * dt;

        // Update the planet's position
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

// Main function
int main() {
    // Open a file to write the data to
    FILE *file = fopen("planets.txt", "w");

    // Simulate the planets
    for (double t = 0; t <= tmax; t += dt) {
        updatePlanets();

        // Write the data to the file
        fprintf(file, "%f", t);
        for (int i = 0; i < numPlanets; i++) {
            fprintf(file, " %e %e %e", planets[i].x, planets[i].y, planets[i].z);
        }
        fprintf(file, "\n");
    }

    // Close the file
    fclose(file);

    return 0;
}