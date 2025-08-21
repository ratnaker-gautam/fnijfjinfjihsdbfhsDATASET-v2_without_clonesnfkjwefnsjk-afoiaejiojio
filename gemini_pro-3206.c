//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the number of planets in the solar system
#define NUM_PLANETS 8

// Define the mass of the sun in kilograms
#define SUN_MASS 1.989e30

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 86400

// Define the scale factor for the simulation
#define SCALE 1e9

// Define the initial positions and velocities of the planets in meters and meters per second
double positions[NUM_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {5.79e10, 0, 0}, // Mercury
    {1.08e11, 0, 0}, // Venus
    {1.5e11, 0, 0}, // Earth
    {2.28e11, 0, 0}, // Mars
    {7.78e11, 0, 0}, // Jupiter
    {1.43e12, 0, 0}, // Saturn
    {2.87e12, 0, 0} // Uranus
};

double velocities[NUM_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {4.74e4, 0, 0}, // Mercury
    {3.5e4, 0, 0}, // Venus
    {3e4, 0, 0}, // Earth
    {2.4e4, 0, 0}, // Mars
    {1.3e4, 0, 0}, // Jupiter
    {9.6e3, 0, 0}, // Saturn
    {6.8e3, 0, 0} // Uranus
};

// Define the masses of the planets in kilograms
double masses[NUM_PLANETS] = {
    SUN_MASS, // Sun
    3.3e23, // Mercury
    4.86e24, // Venus
    5.97e24, // Earth
    6.42e23, // Mars
    1.898e27, // Jupiter
    5.68e26, // Saturn
    8.68e25 // Uranus
};

// Calculate the force on each planet from the sun and other planets
void calculate_forces(double positions[][3], double masses[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) {
                continue;
            }

            double dx = positions[i][0] - positions[j][0];
            double dy = positions[i][1] - positions[j][1];
            double dz = positions[i][2] - positions[j][2];

            double r2 = dx * dx + dy * dy + dz * dz;
            double r = sqrt(r2);

            double force = G * masses[i] * masses[j] / r2;

            forces[i][0] += force * dx / r;
            forces[i][1] += force * dy / r;
            forces[i][2] += force * dz / r;
        }
    }
}

// Update the positions and velocities of the planets
void update_positions_and_velocities(double positions[][3], double velocities[][3], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the positions
        positions[i][0] += velocities[i][0] * DT / SCALE;
        positions[i][1] += velocities[i][1] * DT / SCALE;
        positions[i][2] += velocities[i][2] * DT / SCALE;

        // Update the velocities
        velocities[i][0] += forces[i][0] * DT / masses[i] / SCALE;
        velocities[i][1] += forces[i][1] * DT / masses[i] / SCALE;
        velocities[i][2] += forces[i][2] * DT / masses[i] / SCALE;
    }
}

// Print the positions of the planets to the console
void print_positions(double positions[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: %.2e %.2e %.2e\n", i, positions[i][0], positions[i][1], positions[i][2]);
    }
}

// Main function
int main() {
    // Calculate the forces on each planet
    double forces[NUM_PLANETS][3];
    calculate_forces(positions, masses, forces);

    // Update the positions and velocities of the planets
    update_positions_and_velocities(positions, velocities, forces);

    // Print the positions of the planets to the console
    print_positions(positions);

    return 0;
}