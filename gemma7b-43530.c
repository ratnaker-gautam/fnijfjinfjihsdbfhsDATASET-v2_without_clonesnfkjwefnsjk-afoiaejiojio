//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define G 6.674e-11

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
        {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 1.52e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.9e24, -2.0e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Saturn", 5.3e24, -5.0e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Uranus", 1.0e24, -8.0e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Neptune", 1.0e24, -11.0e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < 6; i++) {
        for (int j = i; j < 6; j++) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;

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

    // Print the final positions and velocities of each planet
    for (int i = 0; i < 6; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f, vx = %.2f, vy = %.2f, vz = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}