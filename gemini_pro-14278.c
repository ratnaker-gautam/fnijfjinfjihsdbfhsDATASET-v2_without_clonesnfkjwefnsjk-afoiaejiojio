//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms.
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram-squared per second squared.
#define GRAVITATIONAL_CONSTANT 6.674e-11

// Define the number of planets in the simulation.
#define NUM_PLANETS 10

// Define the time step in seconds.
#define TIME_STEP 60 * 60 * 24 // One day

// Define the initial positions and velocities of the planets.
double planets[NUM_PLANETS][6] = {
    {0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {1.0e11, 0.0, 0.0, 0.0, 2.0e4, 0.0},
    {2.0e11, 0.0, 0.0, 0.0, -1.0e4, 0.0},
    {3.0e11, 0.0, 0.0, 0.0, 0.0, 2.0e4},
    {4.0e11, 0.0, 0.0, 0.0, 0.0, -1.0e4},
    {5.0e11, 0.0, 0.0, 0.0, 2.0e4, 0.0},
    {6.0e11, 0.0, 0.0, 0.0, -1.0e4, 0.0},
    {7.0e11, 0.0, 0.0, 0.0, 0.0, 2.0e4},
    {8.0e11, 0.0, 0.0, 0.0, 0.0, -1.0e4},
    {9.0e11, 0.0, 0.0, 0.0, 2.0e4, 0.0},
};

// Update the positions and velocities of the planets.
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the net force on the planet.
        double net_force_x = 0.0;
        double net_force_y = 0.0;
        double net_force_z = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) {
                continue;
            }
            // Calculate the distance between the two planets.
            double dx = planets[i][0] - planets[j][0];
            double dy = planets[i][1] - planets[j][1];
            double dz = planets[i][2] - planets[j][2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            // Calculate the force between the two planets.
            double force = GRAVITATIONAL_CONSTANT * planets[i][3] * planets[j][3] / (distance * distance);
            // Calculate the unit vector pointing from the first planet to the second planet.
            double unit_vector_x = dx / distance;
            double unit_vector_y = dy / distance;
            double unit_vector_z = dz / distance;
            // Add the force to the net force.
            net_force_x += force * unit_vector_x;
            net_force_y += force * unit_vector_y;
            net_force_z += force * unit_vector_z;
        }
        // Update the velocity of the planet.
        planets[i][3] += net_force_x / planets[i][3] * TIME_STEP;
        planets[i][4] += net_force_y / planets[i][3] * TIME_STEP;
        planets[i][5] += net_force_z / planets[i][3] * TIME_STEP;
        // Update the position of the planet.
        planets[i][0] += planets[i][3] * TIME_STEP;
        planets[i][1] += planets[i][4] * TIME_STEP;
        planets[i][2] += planets[i][5] * TIME_STEP;
    }
}

// Print the positions and velocities of the planets.
void print_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f)\n", i, planets[i][0], planets[i][1], planets[i][2], planets[i][3], planets[i][4], planets[i][5]);
    }
}

// Main function.
int main() {
    // Update the planets for 1000 time steps.
    for (int i = 0; i < 1000; i++) {
        update_planets();
    }
    // Print the final positions and velocities of the planets.
    print_planets();
    return 0;
}