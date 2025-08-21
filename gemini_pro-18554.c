//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun in Earth masses
#define SUN_MASS 332946.0

// Define the masses of the planets in Earth masses
#define MERCURY_MASS 0.0553
#define VENUS_MASS 0.815
#define EARTH_MASS 1.0
#define MARS_MASS 0.107
#define JUPITER_MASS 317.8
#define SATURN_MASS 95.15
#define URANUS_MASS 14.54
#define NEPTUNE_MASS 17.14

// Define the gravitational constant in Earth masses, km^2 / s^2
#define G 39.4784176

// Define the time step in years
#define DT 0.01

// Define the initial positions and velocities of the planets
double positions[9][3] = {
    {0.0, 0.0, 0.0}, // Sun
    {0.3871, 0.0, 0.0}, // Mercury
    {0.7233, 0.0, 0.0}, // Venus
    {1.0000, 0.0, 0.0}, // Earth
    {1.5237, 0.0, 0.0}, // Mars
    {5.2028, 0.0, 0.0}, // Jupiter
    {9.5370, 0.0, 0.0}, // Saturn
    {19.1892, 0.0, 0.0}, // Uranus
    {30.0689, 0.0, 0.0} // Neptune
};

double velocities[9][3] = {
    {0.0, 0.0, 0.0}, // Sun
    {0.0, 47.87, 0.0}, // Mercury
    {0.0, 35.02, 0.0}, // Venus
    {0.0, 29.78, 0.0}, // Earth
    {0.0, 24.07, 0.0}, // Mars
    {0.0, 13.07, 0.0}, // Jupiter
    {0.0, 9.69, 0.0}, // Saturn
    {0.0, 6.81, 0.0}, // Uranus
    {0.0, 5.43, 0.0} // Neptune
};

// Define the number of planets
#define NUM_PLANETS 9

// Main function
int main() {
    // Print the initial positions and velocities of the planets
    printf("Initial positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
    }
    printf("\n");
    
    printf("Initial velocities:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, velocities[i][0], velocities[i][1], velocities[i][2]);
    }
    printf("\n");

    // Update the positions and velocities of the planets for 100000 time steps
    for (int t = 0; t < 100000; t++) {
        // Calculate the accelerations of the planets due to the sun
        double accelerations[NUM_PLANETS][3];
        for (int i = 1; i < NUM_PLANETS; i++) {
            double dx = positions[i][0] - positions[0][0];
            double dy = positions[i][1] - positions[0][1];
            double dz = positions[i][2] - positions[0][2];
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double a = G * SUN_MASS / (r * r);
            accelerations[i][0] = a * dx / r;
            accelerations[i][1] = a * dy / r;
            accelerations[i][2] = a * dz / r;
        }

        // Calculate the accelerations of the planets due to each other
        for (int i = 1; i < NUM_PLANETS; i++) {
            for (int j = i + 1; j < NUM_PLANETS; j++) {
                double dx = positions[i][0] - positions[j][0];
                double dy = positions[i][1] - positions[j][1];
                double dz = positions[i][2] - positions[j][2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double a = G * positions[i][3] / (r * r);
                accelerations[i][0] += a * dx / r;
                accelerations[i][1] += a * dy / r;
                accelerations[i][2] += a * dz / r;
                accelerations[j][0] -= a * dx / r;
                accelerations[j][1] -= a * dy / r;
                accelerations[j][2] -= a * dz / r;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < 3; j++) {
                positions[i][j] += velocities[i][j] * DT;
                velocities[i][j] += accelerations[i][j] * DT;
            }
        }
    }

    // Print the final positions and velocities of the planets
    printf("Final positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
    }
    printf("\n");
    
    printf("Final velocities:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, velocities[i][0], velocities[i][1], velocities[i][2]);
    }

    return 0;
}