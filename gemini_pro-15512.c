//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define dt 3600 // Time step in seconds

typedef struct {
    double m; // Mass in kg
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double vx; // X-velocity in m/s
    double vy; // Y-velocity in m/s
} planet;

int main() {
    // Create an array of planets
    planet planets[] = {
        {5.972e24, 0, 0, 0, 0}, // Earth
        {7.348e22, 1e8, 0, 0, 1000}, // Moon
        {1.898e27, 1.5e11, 0, 0, 2000}, // Sun
    };

    // Simulate the motion of the planets for 1000 days
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational force between each pair of planets
        for (int j = 0; j < 3; j++) {
            for (int k = j + 1; k < 3; k++) {
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * planets[j].m * planets[k].m / (r * r);
                double fx = f * dx / r;
                double fy = f * dy / r;
                planets[j].vx -= fx / planets[j].m * dt;
                planets[j].vy -= fy / planets[j].m * dt;
                planets[k].vx += fx / planets[k].m * dt;
                planets[k].vy += fy / planets[k].m * dt;
            }
        }

        // Update the positions and velocities of the planets
        for (int j = 0; j < 3; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
        }

        // Print the positions of the planets
        for (int j = 0; j < 3; j++) {
            printf("Planet %d: (%f, %f)\n", j, planets[j].x, planets[j].y);
        }
    }

    return 0;
}