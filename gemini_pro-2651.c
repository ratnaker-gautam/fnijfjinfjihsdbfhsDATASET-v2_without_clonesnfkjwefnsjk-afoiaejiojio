//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define DAYS_PER_YEAR 365.25 // Days in a year
#define PI 3.14159265358979323846 // Pi

// Structure to represent a planet
typedef struct {
    double mass; // Mass of the planet in kilograms
    double radius; // Radius of the planet in meters
    double x; // X-coordinate of the planet in meters
    double y; // Y-coordinate of the planet in meters
    double vx; // X-velocity of the planet in meters per second
    double vy; // Y-velocity of the planet in meters per second
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force between the two planets
    double force = G * p1->mass * p2->mass / (distance * distance);

    // Calculate the direction of the gravitational force
    double angle = atan2(dy, dx);

    // Apply the gravitational force to the two planets
    p1->vx += force * cos(angle) / p1->mass;
    p1->vy += force * sin(angle) / p1->mass;
    p2->vx -= force * cos(angle) / p2->mass;
    p2->vy -= force * sin(angle) / p2->mass;
}

// Function to update the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets, double dt) {
    // Loop over all pairs of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            // Calculate the gravitational force between the two planets
            calculate_gravitational_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to print the positions of the planets
void print_planets(Planet *planets, int num_planets) {
    // Loop over all planets
    for (int i = 0; i < num_planets; i++) {
        // Print the planet's position
        printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Initialize the planets
    Planet planets[] = {
        // Mass, Radius, X, Y, VX, VY
        {1e24, 6.371e6, 0e11, 0e11, 0, 0}, // Earth
        {5.972e24, 6e11, -1.5e12, 0e11, 0, -4e3}, // Jupiter
        {1.899e27, 1.4e12, 2e12, 0e11, 0, -5e3} // Saturn
    };

    // Number of planets
    int num_planets = sizeof(planets) / sizeof(Planet);

    // Time step
    double dt = DAYS_PER_YEAR * 24 * 3600; // Years

    // Number of years to simulate
    int num_years = 100;

    // Loop over the years
    for (int i = 0; i < num_years; i++) {
        // Update the planets
        update_planets(planets, num_planets, dt);

        // Print the planets
        print_planets(planets, num_planets);
    }

    return 0;
}