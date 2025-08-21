//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of planets in the solar system
#define NUM_PLANETS 8

// Define the mass of the sun in kilograms
#define SUN_MASS 1.989e30

// Define the gravitational constant in meters cubed per kilogram squared per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 3600

// Define the initial positions and velocities of the planets
double planets[NUM_PLANETS][6] = {
    {0, 0, 0, 0, 0, 0}, // Sun
    {5.79e10, 0, 0, 0, -3.5e4, 0}, // Mercury
    {1.08e11, 0, 0, 0, -3.0e4, 0}, // Venus
    {1.5e11, 0, 0, 0, -2.4e4, 0}, // Earth
    {2.28e11, 0, 0, 0, -2.0e4, 0}, // Mars
    {7.78e11, 0, 0, 0, -1.3e4, 0}, // Jupiter
    {1.43e12, 0, 0, 0, -9.6e3, 0}, // Saturn
    {2.87e12, 0, 0, 0, -6.8e3, 0}  // Uranus
};

// Calculate the gravitational force between two planets
void calculate_force(double *f, double *p1, double *p2) {
    double dx = p2[0] - p1[0];
    double dy = p2[1] - p1[1];
    double dz = p2[2] - p1[2];
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double force = G * p1[3] * p2[3] / (r * r);
    f[0] = force * dx / r;
    f[1] = force * dy / r;
    f[2] = force * dz / r;
}

// Update the positions and velocities of the planets
void update_positions(double dt) {
    for (int i = 1; i < NUM_PLANETS; i++) {
        // Calculate the gravitational force on the planet
        double f[3];
        calculate_force(f, planets[0], planets[i]);

        // Update the planet's position
        planets[i][0] += planets[i][3] * dt;
        planets[i][1] += planets[i][4] * dt;
        planets[i][2] += planets[i][5] * dt;

        // Update the planet's velocity
        planets[i][3] += f[0] * dt / planets[i][3];
        planets[i][4] += f[1] * dt / planets[i][3];
        planets[i][5] += f[2] * dt / planets[i][3];
    }
}

// Print the positions of the planets
void print_positions() {
    for (int i = 1; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i][6], planets[i][0], planets[i][1], planets[i][2]);
    }
}

// Main function
int main() {
    // Simulate the solar system for 1000 years
    for (int i = 0; i < 1000; i++) {
        update_positions(DT);
    }

    // Print the final positions of the planets
    print_positions();

    return 0;
}