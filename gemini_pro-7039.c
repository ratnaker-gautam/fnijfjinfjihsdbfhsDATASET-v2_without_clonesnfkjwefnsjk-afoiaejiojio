//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the planets
#define NUM_PLANETS 8
#define SUN_MASS 1.989e30 // kg
#define EARTH_MASS 5.972e24 // kg
#define MARS_MASS 6.417e23 // kg
#define JUPITER_MASS 1.899e27 // kg
#define SATURN_MASS 5.685e26 // kg
#define URANUS_MASS 8.683e25 // kg
#define NEPTUNE_MASS 1.024e26 // kg
#define PLUTO_MASS 1.303e22 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 3600 // s

// Define the initial positions and velocities of the planets
double planets[NUM_PLANETS][6] = {
    {0, 0, 0, 0, 0, 0}, // Sun
    {0, 0, 1e4, 0, 1e4, 0}, // Earth
    {0, 0, 2e4, 0, 2e4, 0}, // Mars
    {0, 0, 3e4, 0, 3e4, 0}, // Jupiter
    {0, 0, 4e4, 0, 4e4, 0}, // Saturn
    {0, 0, 5e4, 0, 5e4, 0}, // Uranus
    {0, 0, 6e4, 0, 6e4, 0}, // Neptune
    {0, 0, 7e4, 0, 7e4, 0} // Pluto
};

// Calculate the force on each planet due to the other planets
void calculate_forces(double planets[][6]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                // Calculate the distance between the two planets
                double dx = planets[j][0] - planets[i][0];
                double dy = planets[j][1] - planets[i][1];
                double dz = planets[j][2] - planets[i][2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the force between the two planets
                double f = G * planets[i][3] * planets[j][3] / (r * r);

                // Add the force to the first planet
                planets[i][3] += f * dx / r;
                planets[i][4] += f * dy / r;
                planets[i][5] += f * dz / r;
            }
        }
    }
}

// Update the positions and velocities of the planets
void update_positions(double planets[][6]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the positions
        planets[i][0] += planets[i][3] * DT;
        planets[i][1] += planets[i][4] * DT;
        planets[i][2] += planets[i][5] * DT;

        // Update the velocities
        planets[i][3] += planets[i][3] * DT;
        planets[i][4] += planets[i][4] * DT;
        planets[i][5] += planets[i][5] * DT;
    }
}

// Print the positions of the planets
void print_positions(double planets[][6]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i][0], planets[i][1], planets[i][2]);
    }
}

// Main function
int main() {
    // Calculate the forces on each planet
    calculate_forces(planets);

    // Update the positions and velocities of the planets
    update_positions(planets);

    // Print the positions of the planets
    print_positions(planets);

    return 0;
}