//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double dx;
    double dy;
} planet;

const double G = 6.674e-11;  // Gravitational constant
const int numPlanets = 10;   // Number of planets

int main() {
    planet planets[numPlanets];

    // Initialize the planets
    for (int i = 0; i < numPlanets; i++) {
        planets[i].mass = 1e24;  // Mass in kg
        planets[i].x = rand() % 1000;  // X coordinate in AU
        planets[i].y = rand() % 1000;  // Y coordinate in AU
        planets[i].dx = 0;  // X velocity in AU/year
        planets[i].dy = 0;  // Y velocity in AU/year
    }

    // Simulate the planets for 100 years
    for (int t = 0; t < 100; t++) {
        // Calculate the gravitational force between each pair of planets
        for (int i = 0; i < numPlanets; i++) {
            for (int j = i + 1; j < numPlanets; j++) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * planets[i].mass * planets[j].mass / (r * r);
                planets[i].dx += f * dx / r;
                planets[i].dy += f * dy / r;
                planets[j].dx -= f * dx / r;
                planets[j].dy -= f * dy / r;
            }
        }

        // Update the planets' positions and velocities
        for (int i = 0; i < numPlanets; i++) {
            planets[i].x += planets[i].dx;
            planets[i].y += planets[i].dy;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}