//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms.
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared.
#define GRAVITATIONAL_CONSTANT 6.674e-11

// Define the time step in seconds.
#define TIME_STEP 100

// Define the number of planets in the simulation.
#define NUM_PLANETS 10

// Define the radius of the planets in meters.
#define PLANET_RADIUS 100000

// Define the initial positions and velocities of the planets.
double planet_positions[NUM_PLANETS][3] = {
    {0, 0, 0},
    {1e8, 0, 0},
    {0, 1e8, 0},
    {0, 0, 1e8},
    {-1e8, 0, 0},
    {0, -1e8, 0},
    {0, 0, -1e8},
    {1e8, 1e8, 0},
    {-1e8, -1e8, 0},
    {0, 0, 1e8}
};

double planet_velocities[NUM_PLANETS][3] = {
    {0, 0, 0},
    {0, 1000, 0},
    {1000, 0, 0},
    {0, 0, 1000},
    {0, -1000, 0},
    {-1000, 0, 0},
    {0, 0, -1000},
    {1000, 1000, 0},
    {-1000, -1000, 0},
    {0, 0, 1000}
};

// Define the function to calculate the force between two planets.
void calculate_force(double *force, double *planet1, double *planet2) {
    // Calculate the distance between the two planets.
    double distance = sqrt(pow(planet2[0] - planet1[0], 2) + pow(planet2[1] - planet1[1], 2) + pow(planet2[2] - planet1[2], 2));

    // Calculate the force between the two planets.
    *force = GRAVITATIONAL_CONSTANT * EARTH_MASS * EARTH_MASS / pow(distance, 2);
}

// Define the function to update the positions and velocities of the planets.
void update_positions_and_velocities() {
    // Calculate the force between each pair of planets.
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double force[3];
                calculate_force(force, planet_positions[i], planet_positions[j]);

                // Update the velocities of the planets.
                planet_velocities[i][0] += force[0] * TIME_STEP / EARTH_MASS;
                planet_velocities[i][1] += force[1] * TIME_STEP / EARTH_MASS;
                planet_velocities[i][2] += force[2] * TIME_STEP / EARTH_MASS;

                // Update the positions of the planets.
                planet_positions[i][0] += planet_velocities[i][0] * TIME_STEP;
                planet_positions[i][1] += planet_velocities[i][1] * TIME_STEP;
                planet_positions[i][2] += planet_velocities[i][2] * TIME_STEP;
            }
        }
    }
}

// Define the main function.
int main() {
    // Update the positions and velocities of the planets for a number of time steps.
    for (int i = 0; i < 1000; i++) {
        update_positions_and_velocities();
    }

    // Print the final positions of the planets.
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planet_positions[i][0], planet_positions[i][1], planet_positions[i][2]);
    }

    return 0;
}