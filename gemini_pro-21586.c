//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 / kg^2
#define DT 1.0 // Time step in seconds
#define MAX_PLANETS 100 // Maximum number of planets in the simulation

// Struct to represent a planet
typedef struct {
    double mass; // Mass in kilograms
    double x, y, z; // Position in meters
    double vx, vy, vz; // Velocity in meters per second
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Apply the force to the planets
    p1->vx -= fx / p1->mass * DT;
    p1->vy -= fy / p1->mass * DT;
    p1->vz -= fz / p1->mass * DT;
    p2->vx += fx / p2->mass * DT;
    p2->vy += fy / p2->mass * DT;
    p2->vz += fz / p2->mass * DT;
}

// Function to update the positions and velocities of the planets
void update_planets(Planet *planets, int n) {
    // Calculate the force between each pair of planets
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[MAX_PLANETS];

    // Initialize the planets
    planets[0].mass = 1e24; // Sun
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].z = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 0.0;
    planets[0].vz = 0.0;
    planets[1].mass = 5.972e24; // Earth
    planets[1].x = 1.5e11;
    planets[1].y = 0.0;
    planets[1].z = 0.0;
    planets[1].vx = 0.0;
    planets[1].vy = 30000.0;
    planets[1].vz = 0.0;
    planets[2].mass = 1.899e27; // Jupiter
    planets[2].x = 7.785e11;
    planets[2].y = 0.0;
    planets[2].z = 0.0;
    planets[2].vx = 0.0;
    planets[2].vy = 13070.0;
    planets[2].vz = 0.0;

    // Simulation loop
    for (int i = 0; i < 10000; i++) {
        // Update the positions and velocities of the planets
        update_planets(planets, 3);

        // Print the positions of the planets
        printf("Sun: (%.2e, %.2e, %.2e)\n", planets[0].x, planets[0].y, planets[0].z);
        printf("Earth: (%.2e, %.2e, %.2e)\n", planets[1].x, planets[1].y, planets[1].z);
        printf("Jupiter: (%.2e, %.2e, %.2e)\n", planets[2].x, planets[2].y, planets[2].z);
    }

    return 0;
}