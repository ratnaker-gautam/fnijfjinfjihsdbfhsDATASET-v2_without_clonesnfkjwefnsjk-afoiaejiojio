//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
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
    // Create an array of planets
    Planet planets[] = {
        {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.97e24, 1.51e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 2.16e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.90e24, 5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Saturn", 5.82e24, 8.86e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    // Calculate the forces of gravity between each pair of planets
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * planets[i].mass * planets[j].mass / distance * distance;
                planets[i].vx += force * dx / planets[i].mass;
                planets[i].vy += force * dy / planets[i].mass;
                planets[i].vz += force * dz / planets[i].mass;
            }
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < 5; i++) {
        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;
    }

    // Print the positions of the planets
    for (int i = 0; i < 5; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}