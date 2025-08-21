//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.496e8, 0, 0, 0, 29.783, 0}, // Earth
        {7.349e22, 2.279e8, 0, 0, 0, 24.077, 0}, // Moon
        {6.419e23, -2.411e8, 0, 0, 0, -23.844, 0}, // Mars
        {1.899e27, 7.785e8, 0, 0, 0, 13.069, 0} // Jupiter
    };

    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx += f * dx / r;
            planets[i].vy += f * dy / r;
            planets[i].vz += f * dz / r;
            planets[j].vx -= f * dx / r;
            planets[j].vy -= f * dy / r;
            planets[j].vz -= f * dz / r;
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < 10000; i++) {
        for (int j = 0; j < 5; j++) {
            planets[j].x += planets[j].vx * 1000;
            planets[j].y += planets[j].vy * 1000;
            planets[j].z += planets[j].vz * 1000;
            printf("%d %lf %lf %lf\n", i,
                planets[j].x, planets[j].y, planets[j].z);
        }
        printf("\n");
    }

    return 0;
}