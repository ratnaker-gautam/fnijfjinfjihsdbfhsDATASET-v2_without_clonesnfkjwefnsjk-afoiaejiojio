//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} planet;

#define PLANETS 10
#define G 6.674e-11

int main() {
    planet planets[PLANETS];

    // Initialize planets
    for (int i = 0; i < PLANETS; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (i - PLANETS / 2) * 1e12;
        planets[i].y = 0;
        planets[i].z = 0;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }

    // Calculate forces
    for (int i = 0; i < PLANETS; i++) {
        for (int j = i + 1; j < PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx -= force * dx / r;
            planets[i].vy -= force * dy / r;
            planets[i].vz -= force * dz / r;
            planets[j].vx += force * dx / r;
            planets[j].vy += force * dy / r;
            planets[j].vz += force * dz / r;
        }
    }

    // Update positions
    for (int i = 0; i < PLANETS; i++) {
        planets[i].x += planets[i].vx * 1e6;
        planets[i].y += planets[i].vy * 1e6;
        planets[i].z += planets[i].vz * 1e6;
    }

    // Print positions
    for (int i = 0; i < PLANETS; i++) {
        printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}