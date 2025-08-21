//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define dt 1.0       // Time step in seconds

// Structure to represent a planet
typedef struct {
    double mass;     // Mass in kilograms
    double x;        // X-coordinate in meters
    double y;        // Y-coordinate in meters
    double vx;       // X-velocity in meters per second
    double vy;       // Y-velocity in meters per second
} Planet;

// Function to calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / r * dt;
    p1->vy += f * dy / r * dt;
    p2->vx -= f * dx / r * dt;
    p2->vy -= f * dy / r * dt;
}

// Function to update the positions and velocities of the planets
void updatePlanets(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            calculateForce(&planets[i], &planets[j]);
        }
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to print the positions and velocities of the planets
void printPlanets(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%.2f, %.2f) (%.2f, %.2f)\n", i,
               planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.0e24, 0.0, 0.0, 0.0, 0.0},  // Sun
        {5.97e24, 1.5e11, 0.0, 0.0, 30000.0}, // Earth
        {1.899e27, 2.4e11, 0.0, 0.0, 24000.0}  // Jupiter
    };
    int n = sizeof(planets) / sizeof(Planet);

    // Simulate the motion of the planets for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        updatePlanets(planets, n);
    }

    // Print the final positions and velocities of the planets
    printPlanets(planets, n);

    return 0;
}