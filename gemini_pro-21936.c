//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun and the planets
#define SUN_MASS 1.989e30 // kg
#define MERCURY_MASS 3.302e23 // kg
#define VENUS_MASS 4.869e24 // kg
#define EARTH_MASS 5.972e24 // kg
#define MARS_MASS 6.419e23 // kg
#define JUPITER_MASS 1.899e27 // kg
#define SATURN_MASS 5.685e26 // kg
#define URANUS_MASS 8.683e25 // kg
#define NEPTUNE_MASS 1.024e26 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 3600 // s

// Define the number of planets
#define NUM_PLANETS 8

// Define the initial positions and velocities of the planets
double positions[NUM_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {0.3871e11, 0, 0}, // Mercury
    {0.7233e11, 0, 0}, // Venus
    {1.0000e11, 0, 0}, // Earth
    {1.5240e11, 0, 0}, // Mars
    {5.204e11, 0, 0}, // Jupiter
    {9.54e11, 0, 0}, // Saturn
    {1.922e12, 0, 0} // Uranus
};

double velocities[NUM_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {47400, 0, 0}, // Mercury
    {35020, 0, 0}, // Venus
    {30000, 0, 0}, // Earth
    {24070, 0, 0}, // Mars
    {13070, 0, 0}, // Jupiter
    {9690, 0, 0}, // Saturn
    {6810, 0, 0} // Uranus
};

// Calculate the force on each planet
void calculate_force(double positions[][3], double forces[][3], double masses[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            // Calculate the distance between the two planets
            double dx = positions[j][0] - positions[i][0];
            double dy = positions[j][1] - positions[i][1];
            double dz = positions[j][2] - positions[i][2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the force between the two planets
            double force = G * masses[i] * masses[j] / (distance * distance);

            // Calculate the unit vector pointing from planet i to planet j
            double unit_vector_x = dx / distance;
            double unit_vector_y = dy / distance;
            double unit_vector_z = dz / distance;

            // Calculate the force vector
            forces[i][0] += force * unit_vector_x;
            forces[i][1] += force * unit_vector_y;
            forces[i][2] += force * unit_vector_z;

            forces[j][0] -= force * unit_vector_x;
            forces[j][1] -= force * unit_vector_y;
            forces[j][2] -= force * unit_vector_z;
        }
    }
}

// Update the positions and velocities of the planets
void update_positions_and_velocities(double positions[][3], double velocities[][3], double forces[][3], double masses[], double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the acceleration of the planet
        double acceleration_x = forces[i][0] / masses[i];
        double acceleration_y = forces[i][1] / masses[i];
        double acceleration_z = forces[i][2] / masses[i];

        // Update the velocity of the planet
        velocities[i][0] += acceleration_x * dt;
        velocities[i][1] += acceleration_y * dt;
        velocities[i][2] += acceleration_z * dt;

        // Update the position of the planet
        positions[i][0] += velocities[i][0] * dt;
        positions[i][1] += velocities[i][1] * dt;
        positions[i][2] += velocities[i][2] * dt;
    }
}

// Main function
int main() {
    // Initialize the forces on the planets
    double forces[NUM_PLANETS][3] = {0};

    // Initialize the masses of the planets
    double masses[NUM_PLANETS] = {SUN_MASS, MERCURY_MASS, VENUS_MASS, EARTH_MASS, MARS_MASS, JUPITER_MASS, SATURN_MASS, URANUS_MASS};

    // Simulate the solar system for 100 years
    for (int i = 0; i < 100 * 365 * 24; i++) {
        // Calculate the force on each planet
        calculate_force(positions, forces, masses);

        // Update the positions and velocities of the planets
        update_positions_and_velocities(positions, velocities, forces, masses, DT);
    }

    // Print the final positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
    }

    return 0;
}