//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)

// Structure to represent a planet
typedef struct {
    double mass; // Mass of the planet (kg)
    double radius; // Radius of the planet (m)
    double x, y, z; // Position of the planet (m)
    double vx, vy, vz; // Velocity of the planet (m/s)
} Planet;

// Function to calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the planets
    double force = G * p1->mass * p2->mass / (distance * distance);

    // Calculate the direction of the force
    double fx = force * dx / distance;
    double fy = force * dy / distance;
    double fz = force * dz / distance;

    // Apply the force to the planets
    p1->vx += fx / p1->mass;
    p1->vy += fy / p1->mass;
    p1->vz += fz / p1->mass;
    p2->vx -= fx / p2->mass;
    p2->vy -= fy / p2->mass;
    p2->vz -= fz / p2->mass;
}

// Function to update the positions and velocities of the planets
void updatePlanets(Planet *planets, int numPlanets, double dt) {
    // Update the positions of the planets
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }

    // Update the velocities of the planets
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            calculateForce(&planets[i], &planets[j]);
        }
    }
}

// Function to print the positions and velocities of the planets
void printPlanets(Planet *planets, int numPlanets) {
    // Print the positions of the planets
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }

    // Print the velocities of the planets
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

int main() {
    // Create a system of planets
    Planet planets[] = {
        {1e24, 6.371e6, 0, 0, 0, 0, 0, 0}, // Earth
        {1.899e27, 6.991e7, 1e11, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 3.396e6, -1e11, 0, 0, 0, 0, 0} // Mars
    };
    int numPlanets = sizeof(planets) / sizeof(planets[0]);

    // Set the initial time
    double t = 0;

    // Set the time step
    double dt = 3600; // 1 hour

    // Simulate the system for 1 year
    for (int i = 0; i < 365 * 24; i++) {
        // Update the positions and velocities of the planets
        updatePlanets(planets, numPlanets, dt);

        // Print the positions and velocities of the planets
        //printPlanets(planets, numPlanets);

        // Update the time
        t += dt;
    }

    return 0;
}