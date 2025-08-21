//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun and the planets
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24
#define MARS_MASS 6.417e23
#define JUPITER_MASS 1.898e27
#define SATURN_MASS 5.684e26
#define URANUS_MASS 8.683e25
#define NEPTUNE_MASS 1.024e26

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 1000

// Define the number of planets
#define NUM_PLANETS 8

// Define the structure of a planet
typedef struct {
    double mass;
    double position[3];
    double velocity[3];
} Planet;

// Initialize the planets
Planet planets[] = {
    {SUN_MASS, {0, 0, 0}, {0, 0, 0}},
    {EARTH_MASS, {1e11, 0, 0}, {0, 1e4, 0}},
    {MARS_MASS, {2e11, 0, 0}, {0, 5e3, 0}},
    {JUPITER_MASS, {7e11, 0, 0}, {0, 2e3, 0}},
    {SATURN_MASS, {1.4e12, 0, 0}, {0, 1e3, 0}},
    {URANUS_MASS, {2.8e12, 0, 0}, {0, 500, 0}},
    {NEPTUNE_MASS, {4.5e12, 0, 0}, {0, 250, 0}}
};

// Compute the force on a planet due to all the other planets
void compute_force(Planet* planet) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (planet == &planets[i]) {
            continue;
        }
        double dx = planets[i].position[0] - planet->position[0];
        double dy = planets[i].position[1] - planet->position[1];
        double dz = planets[i].position[2] - planet->position[2];
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double force = G * planet->mass * planets[i].mass / (r * r);
        planet->velocity[0] += force * dx / r * DT;
        planet->velocity[1] += force * dy / r * DT;
        planet->velocity[2] += force * dz / r * DT;
    }
}

// Update the position of a planet
void update_position(Planet* planet) {
    planet->position[0] += planet->velocity[0] * DT;
    planet->position[1] += planet->velocity[1] * DT;
    planet->position[2] += planet->velocity[2] * DT;
}

// Main function
int main() {
    // Run the simulation for 10,000 time steps
    for (int i = 0; i < 10000; i++) {
        // Compute the force on each planet
        for (int j = 0; j < NUM_PLANETS; j++) {
            compute_force(&planets[j]);
        }
        // Update the position of each planet
        for (int j = 0; j < NUM_PLANETS; j++) {
            update_position(&planets[j]);
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].position[0], planets[i].position[1], planets[i].position[2]);
    }

    return 0;
}