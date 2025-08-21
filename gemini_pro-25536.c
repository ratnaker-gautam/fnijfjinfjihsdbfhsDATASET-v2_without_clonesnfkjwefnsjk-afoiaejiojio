//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 86400 // Timestep (1 day)

// Planet struct
typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // x-coordinate (m)
    double y; // y-coordinate (m)
    double z; // z-coordinate (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
    double vz; // z-velocity (m/s)
} Planet;

// Initialize the planets
Planet planets[] = {
    {1.989e30, 6.963e8, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 6.371e6, 1.496e11, 0, 0, 0, 30000, 0}, // Earth
    {7.348e22, 3.389e6, 2.279e11, 0, 0, 0, 20000, 0}, // Venus
    {1.899e27, 6.991e7, 7.785e11, 0, 0, 0, 13000, 0}, // Jupiter
    {5.684e26, 6.027e7, 1.429e12, 0, 0, 0, 9000, 0}, // Saturn
    {8.683e25, 2.536e7, 2.871e12, 0, 0, 0, 6000, 0}, // Uranus
    {1.024e26, 2.476e7, 4.498e12, 0, 0, 0, 5000, 0}, // Neptune
    {1.86e24, 1.151e7, 5.913e12, 0, 0, 0, 4000, 0} // Pluto
};

// Calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / p1->mass * DT;
    p1->vy += f * dy / p1->mass * DT;
    p1->vz += f * dz / p1->mass * DT;
    p2->vx -= f * dx / p2->mass * DT;
    p2->vy -= f * dy / p2->mass * DT;
    p2->vz -= f * dz / p2->mass * DT;
}

// Update the positions and velocities of the planets
void updatePlanets() {
    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            calculateForce(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Print the positions of the planets
void printPlanets() {
    for (int i = 0; i < 8; i++) {
        printf("Planet %d: (%lf, %lf, %lf)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Simulate the solar system for 1000 days
    for (int i = 0; i < 1000; i++) {
        updatePlanets();
    }
    // Print the final positions of the planets
    printPlanets();
    return 0;
}