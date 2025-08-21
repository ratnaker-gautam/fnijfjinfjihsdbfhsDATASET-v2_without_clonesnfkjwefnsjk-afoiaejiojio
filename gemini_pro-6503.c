//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define DT 86400 // Timestep (1 day)
#define NUM_PLANETS 8 // Number of planets

// Planet structure
typedef struct planet {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double z; // Z-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
    double vz; // Z-velocity (m/s)
} planet;

// Initialize the planets
planet planets[] = {
    {1.989e30, 6.96e8, 0, 0, 0, 0, 0, 0}, // Sun
    {3.30e23, 2.44e6, -5.79e10, -1.08e11, 0, 0, 29.78e3, 0}, // Mercury
    {4.86e24, 6.05e6, -1.08e11, -1.94e11, 0, 0, 35.02e3, 0}, // Venus
    {5.97e24, 6.37e6, -1.51e11, -2.44e11, 0, 0, 29.78e3, 0}, // Earth
    {6.42e23, 3.39e6, -2.28e11, -3.29e11, 0, 0, 24.13e3, 0}, // Mars
    {1.89e27, 7.14e7, -7.78e11, -5.91e11, 0, 0, 13.07e3, 0}, // Jupiter
    {5.68e26, 6.03e7, -1.43e12, -1.08e12, 0, 0, 9.68e3, 0}, // Saturn
    {8.68e25, 2.54e7, -2.06e12, -1.58e12, 0, 0, 6.80e3, 0}, // Uranus
    {1.02e26, 2.48e7, -2.87e12, -2.01e12, 0, 0, 5.43e3, 0}, // Neptune
};

// Calculate the force between two planets
void calculateForce(planet *p1, planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / r / p1->mass * DT;
    p1->vy += f * dy / r / p1->mass * DT;
    p1->vz += f * dz / r / p1->mass * DT;
    p2->vx -= f * dx / r / p2->mass * DT;
    p2->vy -= f * dy / r / p2->mass * DT;
    p2->vz -= f * dz / r / p2->mass * DT;
}

// Update the positions and velocities of the planets
void updatePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculateForce(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Print the positions and velocities of the planets
void printPlanets() {
    printf("Positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
    printf("\nVelocities:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

// Main function
int main() {
    // Simulate the solar system for 365 days
    for (int i = 0; i < 365; i++) {
        updatePlanets();
    }
    // Print the final positions and velocities of the planets
    printPlanets();
    return 0;
}