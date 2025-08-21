//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the number of planets in the simulation
#define NUM_PLANETS 10

// Define the maximum number of iterations in the simulation
#define MAX_ITERATIONS 1000

// Define the structure of a planet
typedef struct {
    double mass; // The mass of the planet in kilograms
    double x; // The x-coordinate of the planet in meters
    double y; // The y-coordinate of the planet in meters
    double vx; // The x-component of the planet's velocity in meters per second
    double vy; // The y-component of the planet's velocity in meters per second
} Planet;

// Create an array of planets
Planet planets[NUM_PLANETS];

// Initialize the planets
void initializePlanets() {
    // Set the mass of each planet to 1/10th of the mass of the Earth
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = EARTH_MASS / 10;
    }

    // Set the initial positions and velocities of the planets
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    for (int i = 1; i < NUM_PLANETS; i++) {
        planets[i].x = i * 1e8;
        planets[i].y = 0;
        planets[i].vx = 0;
        planets[i].vy = -i * 100;
    }
}

// Calculate the gravitational force between two planets
void calculateGravitationalForce(Planet *planet1, Planet *planet2) {
    // Calculate the distance between the two planets
    double dx = planet2->x - planet1->x;
    double dy = planet2->y - planet1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force between the two planets
    double force = (G * planet1->mass * planet2->mass) / (distance * distance);

    // Calculate the x- and y-components of the force
    double fx = force * dx / distance;
    double fy = force * dy / distance;

    // Apply the force to the two planets
    planet1->vx -= fx / planet1->mass;
    planet1->vy -= fy / planet1->mass;
    planet2->vx += fx / planet2->mass;
    planet2->vy += fy / planet2->mass;
}

// Update the positions and velocities of the planets
void updatePlanets() {
    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculateGravitationalForce(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
    }
}

// Print the positions of the planets
void printPlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Initialize the planets
    initializePlanets();

    // Update the planets for a specified number of iterations
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        updatePlanets();
    }

    // Print the positions of the planets
    printPlanets();

    return 0;
}