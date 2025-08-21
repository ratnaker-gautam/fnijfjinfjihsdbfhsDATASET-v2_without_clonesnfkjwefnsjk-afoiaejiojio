//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of planets
#define NUM_PLANETS 10

// Define the planet's masses
double planet_masses[NUM_PLANETS] = {
    0.330e24, // Mercury
    4.869e24, // Venus
    5.972e24, // Earth
    0.642e24, // Mars
    1898e24, // Jupiter
    568e24, // Saturn
    86e24, // Uranus
    102e24, // Neptune
    0.013e24, // Pluto
    0.0022e24 // Ceres
};

// Define the planet's radii
double planet_radii[NUM_PLANETS] = {
    2.440e6, // Mercury
    6.052e6, // Venus
    6.371e6, // Earth
    3.390e6, // Mars
    71.492e6, // Jupiter
    60.268e6, // Saturn
    25.559e6, // Uranus
    24.764e6, // Neptune
    1.195e6, // Pluto
    4.76e5 // Ceres
};

// Define the planet's positions
double planet_positions[NUM_PLANETS][3] = {
    {0, 0, 0}, // Mercury
    {0, 0, 0}, // Venus
    {0, 0, 0}, // Earth
    {0, 0, 0}, // Mars
    {0, 0, 0}, // Jupiter
    {0, 0, 0}, // Saturn
    {0, 0, 0}, // Uranus
    {0, 0, 0}, // Neptune
    {0, 0, 0}, // Pluto
    {0, 0, 0} // Ceres
};

// Define the planet's velocities
double planet_velocities[NUM_PLANETS][3] = {
    {0, 0, 0}, // Mercury
    {0, 0, 0}, // Venus
    {0, 0, 0}, // Earth
    {0, 0, 0}, // Mars
    {0, 0, 0}, // Jupiter
    {0, 0, 0}, // Saturn
    {0, 0, 0}, // Uranus
    {0, 0, 0}, // Neptune
    {0, 0, 0}, // Pluto
    {0, 0, 0} // Ceres
};

// Define the time step
double dt = 86400; // 1 day

// Calculate the gravitational force between two planets
void calculate_force(int i, int j)
{
    // Calculate the distance between the two planets
    double dx = planet_positions[i][0] - planet_positions[j][0];
    double dy = planet_positions[i][1] - planet_positions[j][1];
    double dz = planet_positions[i][2] - planet_positions[j][2];
    double distance = sqrt(dx*dx + dy*dy + dz*dz);

    // Calculate the gravitational force
    double force = G * planet_masses[i] * planet_masses[j] / (distance*distance);

    // Calculate the direction of the force
    double fx = force * dx / distance;
    double fy = force * dy / distance;
    double fz = force * dz / distance;

    // Apply the force to the two planets
    planet_velocities[i][0] += fx / planet_masses[i] * dt;
    planet_velocities[i][1] += fy / planet_masses[i] * dt;
    planet_velocities[i][2] += fz / planet_masses[i] * dt;

    planet_velocities[j][0] -= fx / planet_masses[j] * dt;
    planet_velocities[j][1] -= fy / planet_masses[j] * dt;
    planet_velocities[j][2] -= fz / planet_masses[j] * dt;
}

// Update the positions of the planets
void update_positions()
{
    for (int i = 0; i < NUM_PLANETS; i++)
    {
        planet_positions[i][0] += planet_velocities[i][0] * dt;
        planet_positions[i][1] += planet_velocities[i][1] * dt;
        planet_positions[i][2] += planet_velocities[i][2] * dt;
    }
}

// Print the positions of the planets
void print_positions()
{
    for (int i = 0; i < NUM_PLANETS; i++)
    {
        printf("Planet %d: (%f, %f, %f)\n", i+1, planet_positions[i][0], planet_positions[i][1], planet_positions[i][2]);
    }
}

int main()
{
    // Calculate the initial positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++)
    {
        planet_positions[i][0] = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        planet_positions[i][1] = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        planet_positions[i][2] = (rand() / (double)RAND_MAX) * 2 * EARTH_RADIUS - EARTH_RADIUS;

        planet_velocities[i][0] = (rand() / (double)RAND_MAX) * 2000 - 1000;
        planet_velocities[i][1] = (rand() / (double)RAND_MAX) * 2000 - 1000;
        planet_velocities[i][2] = (rand() / (double)RAND_MAX) * 2000 - 1000;
    }

    // Simulate the motion of the planets for 1000 days
    for (int t = 0; t < 1000; t++)
    {
        // Calculate the gravitational forces between all pairs of planets
        for (int i = 0; i < NUM_PLANETS; i++)
        {
            for (int j = i + 1; j < NUM_PLANETS; j++)
            {
                calculate_force(i, j);
            }
        }

        // Update the positions of the planets
        update_positions();

        // Print the positions of the planets
        print_positions();
    }

    return 0;
}