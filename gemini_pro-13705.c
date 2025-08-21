//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define NUM_PLANETS 10000 // Number of planets

// Planet structure
typedef struct {
    double mass; // Mass of the planet
    double x; // X-coordinate of the planet
    double y; // Y-coordinate of the planet
    double vx; // X-component of the planet's velocity
    double vy; // Y-component of the planet's velocity
} Planet;

// Function to calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force between the planets
    double f = (G * p1->mass * p2->mass) / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;

    // Apply the force to the planets
    p1->vx += fx / p1->mass;
    p1->vy += fy / p1->mass;
    p2->vx -= fx / p2->mass;
    p2->vy -= fy / p2->mass;
}

// Function to update the positions of the planets
void update_positions(Planet *planets, int num_planets, double dt) {
    // Update the positions of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[NUM_PLANETS];

    // Initialize the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24; // Mass of the planet in kilograms
        planets[i].x = (rand() / (double)RAND_MAX) * 1e12; // X-coordinate of the planet in meters
        planets[i].y = (rand() / (double)RAND_MAX) * 1e12; // Y-coordinate of the planet in meters
        planets[i].vx = 0; // X-component of the planet's velocity in meters per second
        planets[i].vy = 0; // Y-component of the planet's velocity in meters per second
    }

    // Set the time step
    double dt = 1e6; // Time step in seconds

    // Simulate the gravity for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the force between each pair of planets
        for (int j = 0; j < NUM_PLANETS; j++) {
            for (int k = j + 1; k < NUM_PLANETS; k++) {
                calculate_force(&planets[j], &planets[k]);
            }
        }

        // Update the positions of the planets
        update_positions(planets, NUM_PLANETS, dt);
    }

    return 0;
}