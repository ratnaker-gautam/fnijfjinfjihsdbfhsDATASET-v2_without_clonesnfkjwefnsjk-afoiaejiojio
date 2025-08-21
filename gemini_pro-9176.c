//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant

typedef struct {
    double mass;
    double x, y, z;  // Position
    double vx, vy, vz;  // Velocity
} Planet;

int main() {
    // Create a bunch of planets!
    Planet planets[] = {
        {1e24,  0,   0,   0,   0,   0,   0},  // Sun
        {5.972e24, 0, 1.5e8, 0,  3e4,  0,   0},  // Earth
        {7.348e22, 0, 2.4e8, 0,  1e4,  0,   0},  // Mars
        {1.898e27, 0, 7.5e8, 0,  1e3,  0,   0},  // Jupiter
        {5.685e26, 0, 9.5e8, 0,  9e2,  0,   0},  // Saturn
        {8.683e25, 0, 1.5e9, 0,  6e2,  0,   0},  // Uranus
        {1.024e26, 0, 2.8e9, 0,  5e2,  0,   0},  // Neptune
    };

    const int N = sizeof(planets) / sizeof(Planet);

    // Calculate the gravitational forces between each pair of planets.
    double forces[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) continue;  // Don't calculate the force on itself.

            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;

            double r = sqrt(dx*dx + dy*dy + dz*dz);
            forces[i][j] = G * planets[i].mass * planets[j].mass / (r*r);
        }
    }

    // Update the planets' positions and velocities for 1000 time steps.
    const double dt = 3600;  // Time step in seconds
    for (int t = 0; t < 1000; t++) {
        // Update the positions.
        for (int i = 0; i < N; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        // Update the velocities.
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (i == j) continue;  // Don't calculate the force on itself.

                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;

                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double force = G * planets[i].mass * planets[j].mass / (r*r);

                planets[i].vx += force * dx / r * dt / planets[i].mass;
                planets[i].vy += force * dy / r * dt / planets[i].mass;
                planets[i].vz += force * dz / r * dt / planets[i].mass;
            }
        }
    }

    // Print the final positions of the planets.
    for (int i = 0; i < N; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i+1, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}