//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets and the sun in Earth masses
#define SUN_MASS 332946.0
#define MERCURY_MASS 0.0553
#define VENUS_MASS 0.815
#define EARTH_MASS 1.0
#define MARS_MASS 0.107
#define JUPITER_MASS 317.8
#define SATURN_MASS 95.2
#define URANUS_MASS 14.5
#define NEPTUNE_MASS 17.1

// Define the gravitational constant in AU^3 / (Earth mass * day^2)
#define G 0.0002959

// Define the time step in days
#define DT 1

// Define the number of planets in the simulation
#define NUM_PLANETS 8

// Define the structure of a planet
typedef struct {
    double mass; // Mass in Earth masses
    double x; // Position in AU
    double y; // Position in AU
    double z; // Position in AU
    double vx; // Velocity in AU/day
    double vy; // Velocity in AU/day
    double vz; // Velocity in AU/day
} Planet;

// Initialize the planets
Planet planets[NUM_PLANETS] = {
    {SUN_MASS, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {MERCURY_MASS, 0.39, 0.0, 0.0, 0.0, 12.44, 0.0},
    {VENUS_MASS, 0.72, 0.0, 0.0, 0.0, 7.28, 0.0},
    {EARTH_MASS, 1.0, 0.0, 0.0, 0.0, 6.81, 0.0},
    {MARS_MASS, 1.52, 0.0, 0.0, 0.0, 4.95, 0.0},
    {JUPITER_MASS, 5.2, 0.0, 0.0, 0.0, 1.80, 0.0},
    {SATURN_MASS, 9.54, 0.0, 0.0, 0.0, 1.19, 0.0},
    {URANUS_MASS, 19.22, 0.0, 0.0, 0.0, 0.84, 0.0},
    {NEPTUNE_MASS, 30.11, 0.0, 0.0, 0.0, 0.79, 0.0}
};

// Calculate the force acting on a planet due to the gravitational attraction of all other planets
void calculate_force(Planet *planet) {
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (i != planet - planets) {
            double dx = planet->x - planets[i].x;
            double dy = planet->y - planets[i].y;
            double dz = planet->z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planet->mass * planets[i].mass / (r * r);
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }
    }
    planet->vx += fx * DT / planet->mass;
    planet->vy += fy * DT / planet->mass;
    planet->vz += fz * DT / planet->mass;
}

// Update the positions and velocities of the planets
void update_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        calculate_force(&planets[i]);
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Print the positions of the planets
void print_planets() {
    printf("Positions of the planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Simulate the solar system for 1000 days
    for (int i = 0; i < 1000; i++) {
        update_planets();
    }

    // Print the final positions of the planets
    print_planets();

    return 0;
}