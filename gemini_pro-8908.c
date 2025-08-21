//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun and planets in Earth masses
#define SUN_MASS 332946.0
#define MERCURY_MASS 0.055
#define VENUS_MASS 0.815
#define EARTH_MASS 1.0
#define MARS_MASS 0.107
#define JUPITER_MASS 317.8
#define SATURN_MASS 95.15
#define URANUS_MASS 14.54
#define NEPTUNE_MASS 17.14

// Define the gravitational constant
#define G 6.67408e-11

// Define the time step
#define DT 1000.0

// Define the number of planets
#define NUM_PLANETS 8

// Define the initial positions and velocities of the planets
double positions[NUM_PLANETS][3] = {
    {0.0, 0.0, 0.0},  // Sun
    {0.387, 0.0, 0.0},  // Mercury
    {0.723, 0.0, 0.0},  // Venus
    {1.0, 0.0, 0.0},   // Earth
    {1.524, 0.0, 0.0},  // Mars
    {5.203, 0.0, 0.0},  // Jupiter
    {9.539, 0.0, 0.0},  // Saturn
    {19.18, 0.0, 0.0}   // Uranus
};

double velocities[NUM_PLANETS][3] = {
    {0.0, 0.0, 0.0},  // Sun
    {47.4, 0.0, 0.0},  // Mercury
    {35.0, 0.0, 0.0},  // Venus
    {29.8, 0.0, 0.0},  // Earth
    {24.1, 0.0, 0.0},  // Mars
    {13.1, 0.0, 0.0},  // Jupiter
    {9.7, 0.0, 0.0},   // Saturn
    {6.8, 0.0, 0.0}    // Uranus
};

// Define the main function
int main() {
    // Initialize the simulation
    double time = 0.0;
    double dt = DT;

    // Run the simulation
    while (time < 100000000.0) {
        // Calculate the forces on each planet
        double forces[NUM_PLANETS][3];
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double dx = positions[i][0] - positions[j][0];
                    double dy = positions[i][1] - positions[j][1];
                    double dz = positions[i][2] - positions[j][2];
                    double r = sqrt(dx * dx + dy * dy + dz * dz);
                    double f = G * (positions[i][0] * positions[j][0] + positions[i][1] * positions[j][1] + positions[i][2] * positions[j][2]) / (r * r * r * r * r);
                    forces[i][0] += f * dx / r;
                    forces[i][1] += f * dy / r;
                    forces[i][2] += f * dz / r;
                }
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            positions[i][0] += velocities[i][0] * dt;
            positions[i][1] += velocities[i][1] * dt;
            positions[i][2] += velocities[i][2] * dt;
            velocities[i][0] += forces[i][0] * dt / positions[i][0];
            velocities[i][1] += forces[i][1] * dt / positions[i][1];
            velocities[i][2] += forces[i][2] * dt / positions[i][2];
        }

        // Update the time
        time += dt;

        // Print the positions of the planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("%f %f %f\n", positions[i][0], positions[i][1], positions[i][2]);
        }
    }

    return 0;
}