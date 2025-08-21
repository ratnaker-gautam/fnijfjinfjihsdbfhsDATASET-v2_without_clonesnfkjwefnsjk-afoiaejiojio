//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets (in Earth masses)
#define MASS_SUN     1.0
#define MASS_MERCURY 0.055
#define MASS_VENUS   0.815
#define MASS_EARTH   1.0
#define MASS_MARS    0.107
#define MASS_JUPITER 317.8
#define MASS_SATURN  95.2
#define MASS_URANUS  14.5
#define MASS_NEPTUNE 17.1

// Define the gravitational constant (in AU^3 / (Msun * day^2))
#define G 0.0002959

// Define the time step (in days)
#define DT 0.01

// Define the number of planets
#define N_PLANETS 8

// Define the initial positions and velocities of the planets (in AU and AU/day)
double positions[N_PLANETS][3] = {
    {0.0, 0.0, 0.0}, // Sun
    {0.387, 0.0, 0.0}, // Mercury
    {0.723, 0.0, 0.0}, // Venus
    {1.0, 0.0, 0.0}, // Earth
    {1.524, 0.0, 0.0}, // Mars
    {5.203, 0.0, 0.0}, // Jupiter
    {9.537, 0.0, 0.0}, // Saturn
    {19.191, 0.0, 0.0}  // Uranus
};

double velocities[N_PLANETS][3] = {
    {0.0, 0.0, 0.0}, // Sun
    {0.0, 12.44, 0.0}, // Mercury
    {0.0, 7.28, 0.0}, // Venus
    {0.0, 6.00, 0.0}, // Earth
    {0.0, 4.74, 0.0}, // Mars
    {0.0, 2.64, 0.0}, // Jupiter
    {0.0, 1.85, 0.0}, // Saturn
    {0.0, 1.28, 0.0}  // Uranus
};

// Define the function to calculate the acceleration of a planet (in AU/day^2)
void calculate_acceleration(double positions[][3], double velocities[][3], double accelerations[][3], int n_planets) {
    for (int i = 0; i < n_planets; i++) {
        for (int j = 0; j < n_planets; j++) {
            if (i != j) {
                // Calculate the distance between the two planets (in AU)
                double dx = positions[i][0] - positions[j][0];
                double dy = positions[i][1] - positions[j][1];
                double dz = positions[i][2] - positions[j][2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                // Calculate the acceleration due to the other planet (in AU/day^2)
                double acceleration = G * MASS_SUN / (distance * distance);

                // Add the acceleration to the total acceleration of the planet
                accelerations[i][0] += acceleration * dx / distance;
                accelerations[i][1] += acceleration * dy / distance;
                accelerations[i][2] += acceleration * dz / distance;
            }
        }
    }
}

// Define the function to update the positions and velocities of the planets
void update_positions_and_velocities(double positions[][3], double velocities[][3], double accelerations[][3], int n_planets, double dt) {
    for (int i = 0; i < n_planets; i++) {
        // Update the positions of the planet
        positions[i][0] += velocities[i][0] * dt;
        positions[i][1] += velocities[i][1] * dt;
        positions[i][2] += velocities[i][2] * dt;

        // Update the velocities of the planet
        velocities[i][0] += accelerations[i][0] * dt;
        velocities[i][1] += accelerations[i][1] * dt;
        velocities[i][2] += accelerations[i][2] * dt;
    }
}

int main() {
    // Define the accelerations of the planets (in AU/day^2)
    double accelerations[N_PLANETS][3];

    // Loop over the time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the acceleration of each planet
        calculate_acceleration(positions, velocities, accelerations, N_PLANETS);

        // Update the positions and velocities of each planet
        update_positions_and_velocities(positions, velocities, accelerations, N_PLANETS, DT);
    }

    // Print the final positions of the planets
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
    }

    return 0;
}