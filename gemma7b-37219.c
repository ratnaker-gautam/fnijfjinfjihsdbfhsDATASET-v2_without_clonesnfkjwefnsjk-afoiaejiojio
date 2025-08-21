//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: surrealist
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
        {"Mercury", 3.30e24, -5.90e11, 2.56e11, 0.0, 4.80e3, -3.10e3, 0.0},
        {"Venus", 4.86e24, -2.06e11, -6.32e11, 0.0, 2.03e3, -3.06e3, 0.0},
        {"Earth", 5.97e24, -6.36e11, -1.58e11, 0.0, -0.67e3, -1.03e3, 0.0},
        {"Mars", 0.64e24, -4.80e11, -2.06e11, 0.0, -0.26e3, -0.52e3, 0.0}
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
                planets[i].vx += force * dx / planets[i].mass;
                planets[i].vy += force * dy / planets[i].mass;
                planets[i].vz += force * dz / planets[i].mass;
            }
        }
    }

    // Print the final positions and velocities of the planets
    for (int i = 0; i < 5; i++) {
        printf("%s: x = %.2e, y = %.2e, z = %.2e, vx = %.2e, vy = %.2e, vz = %.2e\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}