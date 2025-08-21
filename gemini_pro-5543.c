//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11  // Gravitational constant in N*(m^2 / kg^2)
#define dt 3600        // Time step in seconds

typedef struct {
    double m;      // Mass in kg
    double x;      // X-coordinate in m
    double y;      // Y-coordinate in m
    double vx;     // X-velocity in m/s
    double vy;     // Y-velocity in m/s
} Planet;

Planet planets[100];  // Array of planets

void initializePlanets() {
    // Initialize the planets with random masses, positions, and velocities
    for (int i = 0; i < 100; i++) {
        planets[i].m = (double)rand() / RAND_MAX * 1000000;  // Mass in kg
        planets[i].x = (double)rand() / RAND_MAX * 100000000;  // X-coordinate in m
        planets[i].y = (double)rand() / RAND_MAX * 100000000;  // Y-coordinate in m
        planets[i].vx = (double)rand() / RAND_MAX * 100;  // X-velocity in m/s
        planets[i].vy = (double)rand() / RAND_MAX * 100;  // Y-velocity in m/s
    }
}

void updatePositions() {
    // Update the positions of the planets using the leapfrog method
    for (int i = 0; i < 100; i++) {
        // Calculate the acceleration of the planet
        double ax = 0, ay = 0;
        for (int j = 0; j < 100; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r2 = dx * dx + dy * dy;
            double r3 = r2 * sqrt(r2);
            ax += G * planets[j].m * dx / r3;
            ay += G * planets[j].m * dy / r3;
        }

        // Update the velocity of the planet
        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;

        // Update the position of the planet
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void drawPlanets() {
    // Draw the planets using ASCII characters
    for (int i = 0; i < 100; i++) {
        printf("O");
    }
    printf("\n");
}

int main() {
    // Initialize the planets
    initializePlanets();

    // Run the simulation for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Update the positions of the planets
        updatePositions();

        // Draw the planets
        drawPlanets();
    }

    return 0;
}