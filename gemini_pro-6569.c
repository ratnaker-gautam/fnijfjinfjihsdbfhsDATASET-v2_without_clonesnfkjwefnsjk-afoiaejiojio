//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define dt 0.01 // Time step (s)
#define N 100 // Number of planets

typedef struct {
    double m; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} Planet;

int main() {
    // Initialize planets
    Planet planets[N];
    for (int i = 0; i < N; i++) {
        planets[i].m = 1e24; // Mass (kg)
        planets[i].x = (double)rand() / RAND_MAX * 1e12; // Position (m)
        planets[i].y = (double)rand() / RAND_MAX * 1e12; // Position (m)
        planets[i].vx = (double)rand() / RAND_MAX * 100; // Velocity (m/s)
        planets[i].vy = (double)rand() / RAND_MAX * 100; // Velocity (m/s)
    }

    // Simulation loop
    for (int k = 0; k < 10000; k++) {
        // Calculate gravitational forces
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * planets[i].m * planets[j].m / (r * r);
                planets[i].vx += dt * f * dx / r;
                planets[i].vy += dt * f * dy / r;
                planets[j].vx -= dt * f * dx / r;
                planets[j].vy -= dt * f * dy / r;
            }
        }

        // Update positions
        for (int i = 0; i < N; i++) {
            planets[i].x += dt * planets[i].vx;
            planets[i].y += dt * planets[i].vy;
        }
    }

    // Print results
    for (int i = 0; i < N; i++) {
        printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}