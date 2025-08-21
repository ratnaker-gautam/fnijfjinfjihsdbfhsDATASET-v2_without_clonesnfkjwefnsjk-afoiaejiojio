//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 86400 // Timestep in seconds (1 day)

// Define the planets
typedef struct {
    double mass; // Mass in kg
    double x; // Position in x-direction in m
    double y; // Position in y-direction in m
    double z; // Position in z-direction in m
    double vx; // Velocity in x-direction in m/s
    double vy; // Velocity in y-direction in m/s
    double vz; // Velocity in z-direction in m/s
} Planet;

// Initialize the planets
Planet planets[] = {
    {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 5.79e10, 0, 0, 0, 12200, 0}, // Mercury
    {7.348e22, 1.082e11, 0, 0, 0, 107000, 0}, // Venus
    {5.972e24, 1.5e11, 0, 0, 0, 20000, 0}, // Earth
    {1.899e27, 2.4e11, 0, 0, 0, 13000, 0}, // Mars
    {1.899e27, 7.78e11, 0, 0, 0, 8500, 0}, // Jupiter
    {5.685e26, 1.43e12, 0, 0, 0, 7000, 0}, // Saturn
    {8.683e25, 2.87e12, 0, 0, 0, 6000, 0}, // Uranus
    {1.024e26, 4.5e12, 0, 0, 0, 5000, 0} // Neptune
};

// Number of planets
#define N_PLANETS (sizeof(planets) / sizeof(Planet))

// Calculate the force between two planets
void calc_force(Planet *p1, Planet *p2) {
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
void update_planets() {
    for (int i = 0; i < N_PLANETS; i++) {
        for (int j = i + 1; j < N_PLANETS; j++) {
            calc_force(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
        planets[i].z += planets[i].vz * DT;
    }
}

// Print the positions of the planets
void print_planets() {
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet %d: (%.2e, %.2e, %.2e)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    // Simulate the solar system for 100 years
    for (int i = 0; i < 100 * 365; i++) {
        update_planets();
        }
    print_planets();
    return 0;
}