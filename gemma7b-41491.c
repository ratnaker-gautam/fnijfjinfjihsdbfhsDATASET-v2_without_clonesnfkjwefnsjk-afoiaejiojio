//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
#define GRAV_CONST 6.674e-11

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
    Planet planets[NUM_PLANETS] = {
        {"Sun", 1e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mercury", 0.055, -2.5e11, 0.0, 0.0, 48.0, 0.0, 0.0},
        {"Venus", 0.815, -2.0e11, 0.0, 0.0, -52.0, 0.0, 0.0},
        {"Earth", 0.059, -1.5e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.064, -1.2e11, 0.0, 0.0, 24.0, 0.0, 0.0}
    };

    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAV_CONST * planets[i].mass * planets[j].mass / distance * distance;
                planets[i].vx += force * dx / planets[i].mass;
                planets[i].vy += force * dy / planets[i].mass;
                planets[i].vz += force * dz / planets[i].mass;
            }
        }
    }

    // Print the final positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f, vx = %.2f, vy = %.2f, vz = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}