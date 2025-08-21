//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {

    // Create a list of planets
    Planet planets[] = {
        {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.97e24, 1.52e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 2.48e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Venus", 0.813e24, 6.72e10, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.90e24, -5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * planets[i].mass * planets[j].mass / distance * distance;

                // Apply the force to each planet
                planets[i].vx += force * dx / planets[i].mass;
                planets[i].vy += force * dy / planets[i].mass;
                planets[i].vz += force * dz / planets[i].mass;

                planets[j].vx -= force * dx / planets[j].mass;
                planets[j].vy -= force * dy / planets[j].mass;
                planets[j].vz -= force * dz / planets[j].mass;
            }
        }
    }

    // Simulate the motion of the planets
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < 5; i++) {
            planets[i].x += planets[i].vx * t / 1000.0;
            planets[i].y += planets[i].vy * t / 1000.0;
            planets[i].z += planets[i].vz * t / 1000.0;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < 5; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}