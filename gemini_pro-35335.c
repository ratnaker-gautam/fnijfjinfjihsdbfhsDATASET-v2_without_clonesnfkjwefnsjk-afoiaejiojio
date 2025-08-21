//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    // Create an array of planets
    Planet planets[10];

    // Initialize the planets
    for (int i = 0; i < 10; i++) {
        planets[i].mass = 1e24;
        planets[i].x = rand() % 1000000;
        planets[i].y = rand() % 1000000;
        planets[i].z = rand() % 1000000;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }

    // Run the simulation for 10000 time steps
    for (int t = 0; t < 10000; t++) {
        // Calculate the gravitational force between each pair of planets
        for (int i = 0; i < 10; i++) {
            for (int j = i + 1; j < 10; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * planets[i].mass * planets[j].mass / (r * r);
                planets[i].vx += force * dx / r;
                planets[i].vy += force * dy / r;
                planets[i].vz += force * dz / r;
                planets[j].vx -= force * dx / r;
                planets[j].vy -= force * dy / r;
                planets[j].vz -= force * dz / r;
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < 10; i++) {
            planets[i].x += planets[i].vx;
            planets[i].y += planets[i].vy;
            planets[i].z += planets[i].vz;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < 10; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}