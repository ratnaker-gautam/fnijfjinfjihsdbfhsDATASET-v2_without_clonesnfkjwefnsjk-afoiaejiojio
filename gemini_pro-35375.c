//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 kg^-2
#define DT 1 // Time step in seconds

typedef struct {
    double mass; // Mass in kg
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the two planets
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Apply the force to the first planet
    p1->vx -= fx / p1->mass * DT;
    p1->vy -= fy / p1->mass * DT;
    p1->vz -= fz / p1->mass * DT;

    // Apply the force to the second planet
    p2->vx += fx / p2->mass * DT;
    p2->vy += fy / p2->mass * DT;
    p2->vz += fz / p2->mass * DT;
}

int main() {
    // Create an array of planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 0, 30000, 0}, // Earth
        {1.899e27, 2.28e11, 0, 0, 0, 20000, 0}, // Jupiter
    };

    // Simulate the motion of the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the forces between all pairs of planets
        for (int j = 0; j < 3; j++) {
            for (int k = j + 1; k < 3; k++) {
                calculate_force(&planets[j], &planets[k]);
            }
        }

        // Update the positions and velocities of the planets
        for (int j = 0; j < 3; j++) {
            planets[j].x += planets[j].vx * DT;
            planets[j].y += planets[j].vy * DT;
            planets[j].z += planets[j].vz * DT;
        }

        // Print the positions of the planets
        printf("Positions at time %d:\n", i * DT);
        for (int j = 0; j < 3; j++) {
            printf("Planet %d: (%.2f, %.2f, %.2f)\n", j, planets[j].x, planets[j].y, planets[j].z);
        }
        printf("\n");
    }

    return 0;
}