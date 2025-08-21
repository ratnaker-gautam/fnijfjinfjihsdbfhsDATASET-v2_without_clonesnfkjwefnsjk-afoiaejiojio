//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1000 // Time step (s)
#define N 1000 // Number of planets

typedef struct {
    double m; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

int main() {
    // Initialize planets
    Planet planets[N];
    for (int i = 0; i < N; i++) {
        planets[i].m = 1e24; // Mass (kg)
        planets[i].x = rand() % 1000000000; // X-coordinate (m)
        planets[i].y = rand() % 1000000000; // Y-coordinate (m)
        planets[i].vx = 0; // X-velocity (m/s)
        planets[i].vy = 0; // Y-velocity (m/s)
    }

    // Main loop
    while (1) {
        // Calculate forces
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                // Calculate distance between planets
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate gravitational force
                double f = G * planets[i].m * planets[j].m / (r * r);

                // Calculate acceleration
                double ax = f * dx / r;
                double ay = f * dy / r;

                // Update velocities
                planets[i].vx += ax * DT;
                planets[i].vy += ay * DT;
                planets[j].vx -= ax * DT;
                planets[j].vy -= ay * DT;
            }
        }

        // Update positions
        for (int i = 0; i < N; i++) {
            planets[i].x += planets[i].vx * DT;
            planets[i].y += planets[i].vy * DT;
        }
    }

    return 0;
}