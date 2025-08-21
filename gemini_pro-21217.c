//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun in kilograms
#define SUN_MASS 1.989e30

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 86400

// Define the number of planets in the solar system
#define NUM_PLANETS 8

// Define the masses of the planets in kilograms
double planet_masses[NUM_PLANETS] = {
    5.972e24, // Mercury
    1.083e25, // Venus
    5.972e24, // Earth
    1.899e27, // Mars
    9.548e24, // Jupiter
    2.687e26, // Saturn
    5.685e26, // Uranus
    8.683e25  // Neptune
};

// Define the initial positions of the planets in meters
double planet_positions[NUM_PLANETS][3] = {
    {5.79e10, 0, 0}, // Mercury
    {1.082e11, 0, 0}, // Venus
    {1.496e11, 0, 0}, // Earth
    {2.279e11, 0, 0}, // Mars
    {7.785e11, 0, 0}, // Jupiter
    {1.433e12, 0, 0}, // Saturn
    {2.872e12, 0, 0}, // Uranus
    {4.495e12, 0, 0}  // Neptune
};

// Define the initial velocities of the planets in meters per second
double planet_velocities[NUM_PLANETS][3] = {
    {0, 47400, 0}, // Mercury
    {0, 35020, 0}, // Venus
    {0, 30290, 0}, // Earth
    {0, 24070, 0}, // Mars
    {0, 13070, 0}, // Jupiter
    {0, 9690, 0}, // Saturn
    {0, 6810, 0}, // Uranus
    {0, 5470, 0}  // Neptune
};

// Calculate the force between two planets in newtons
double calculate_force(double m1, double m2, double dx, double dy, double dz) {
    return G * m1 * m2 / (dx * dx + dy * dy + dz * dz);
}

// Update the positions and velocities of the planets
void update_planets() {
    // Calculate the forces between all pairs of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            // Calculate the distance between the planets
            double dx = planet_positions[j][0] - planet_positions[i][0];
            double dy = planet_positions[j][1] - planet_positions[i][1];
            double dz = planet_positions[j][2] - planet_positions[i][2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the force between the planets
            double force = calculate_force(planet_masses[i], planet_masses[j], dx, dy, dz);

            // Update the acceleration of the planets
            planet_velocities[i][0] += DT * force * dx / distance;
            planet_velocities[i][1] += DT * force * dy / distance;
            planet_velocities[i][2] += DT * force * dz / distance;
            planet_velocities[j][0] -= DT * force * dx / distance;
            planet_velocities[j][1] -= DT * force * dy / distance;
            planet_velocities[j][2] -= DT * force * dz / distance;
        }
    }

    // Update the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planet_positions[i][0] += DT * planet_velocities[i][0];
        planet_positions[i][1] += DT * planet_velocities[i][1];
        planet_positions[i][2] += DT * planet_velocities[i][2];
    }
}

// Print the positions of the planets
void print_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2e, %.2e, %.2e)\n", i + 1, planet_positions[i][0], planet_positions[i][1], planet_positions[i][2]);
    }
}

int main() {
    // Simulate the solar system for 100 years
    for (int i = 0; i < 100 * 365; i++) {
        update_planets();
    }

    // Print the final positions of the planets
    print_planets();

    return 0;
}