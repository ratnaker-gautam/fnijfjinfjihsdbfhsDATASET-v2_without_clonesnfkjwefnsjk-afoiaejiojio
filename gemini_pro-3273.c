//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Gravitational constant
#define G 6.674e-11

// Time step
#define DT 1e7

// Number of planets
#define N 100

// Data structure for a planet
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} planet_t;

// Function to calculate the gravitational force between two planets
void calculate_force(planet_t *p1, planet_t *p2) {
    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);

    // Calculate the gravitational force
    double f = G * p1->mass * p2->mass / (r*r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Add the force to the first planet
    p1->vx += fx * DT / p1->mass;
    p1->vy += fy * DT / p1->mass;
    p1->vz += fz * DT / p1->mass;

    // Add the negative force to the second planet
    p2->vx -= fx * DT / p2->mass;
    p2->vy -= fy * DT / p2->mass;
    p2->vz -= fz * DT / p2->mass;
}

// Function to update the positions of the planets
void update_positions(planet_t *planets) {
    for (int i = 0; i < N; i++) {
        // Update the position of the planet
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Main function
int main() {
    // Create an array of planets
    planet_t planets[N];

    // Initialize the planets
    for (int i = 0; i < N; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (double)rand() / RAND_MAX * 1e12;
        planets[i].y = (double)rand() / RAND_MAX * 1e12;
        planets[i].z = (double)rand() / RAND_MAX * 1e12;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }

    // Simulate the planets
    for (int i = 0; i < 1000; i++) {
        // Calculate the forces between the planets
        for (int j = 0; j < N; j++) {
            for (int k = j + 1; k < N; k++) {
                calculate_force(&planets[j], &planets[k]);
            }
        }

        // Update the positions of the planets
        update_positions(planets);
    }

    // Print the positions of the planets
    for (int i = 0; i < N; i++) {
        printf("Planet %d: x = %.2e, y = %.2e, z = %.2e\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}