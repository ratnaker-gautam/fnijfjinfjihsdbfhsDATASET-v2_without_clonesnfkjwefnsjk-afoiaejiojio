//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun in Earth masses
#define SUN_MASS 332946.0

// Define the gravitational constant in AU^3/(Earth mass * day^2)
#define G 0.00029591220828

// Define the time step in days
#define DT 10.0

// Define the number of planets and initialize their properties
#define NUM_PLANETS 8
struct planet {
    double mass; // Earth masses
    double x; // AU
    double y; // AU
    double z; // AU
    double vx; // AU/day
    double vy; // AU/day
    double vz; // AU/day
};

struct planet planets[] = {
    {0.000003003, 0.3871, 0.0, 0.0, 0.0, 12.44, 0.0}, // Mercury
    {0.000048685, 0.7233, 0.0, 0.0, 0.0, 9.78, 0.0}, // Venus
    {1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Earth
    {0.000064191, 1.524, 0.0, 0.0, 0.0, 6.81, 0.0}, // Mars
    {0.000000300, 5.204, 0.0, 0.0, 0.0, 2.41, 0.0}, // Jupiter
    {0.000000030, 9.582, 0.0, 0.0, 0.0, 1.31, 0.0}, // Saturn
    {0.000000003, 19.229, 0.0, 0.0, 0.0, 0.68, 0.0}, // Uranus
    {0.000000000, 30.110, 0.0, 0.0, 0.0, 0.44, 0.0}, // Neptune
};

// Function to calculate the gravitational force between two planets
void calculate_force(struct planet *p1, struct planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p1->vz += f * dz / r;
    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
    p2->vz -= f * dz / r;
}

// Function to update the positions and velocities of the planets
void update_planets() {
    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Function to print the positions of the planets
void print_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Update the planets for a number of time steps
    for (int i = 0; i < 10000; i++) {
        update_planets();
    }

    // Print the final positions of the planets
    print_planets();

    return 0;
}