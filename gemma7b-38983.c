//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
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
    Planet planets[NUM_PLANETS] = {
        {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mercury", 3.301e24, -5.90e11, 0.0, 0.0, -4.80e3, 0.0, 0.0},
        {"Venus", 4.86e24, -2.46e11, 0.0, 0.0, -1.60e3, 0.0, 0.0},
        {"Earth", 5.972e24, -1.52e11, 0.0, 0.0, -0.60e3, 0.0, 0.0},
        {"Mars", 0.643e24, -2.64e11, 0.0, 0.0, -0.20e3, 0.0, 0.0}
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        double acceleration_x = 0.0;
        double acceleration_y = 0.0;
        double acceleration_z = 0.0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * planets[j].mass * planets[i].mass / distance * distance;

                acceleration_x += force * dx / planets[i].mass;
                acceleration_y += force * dy / planets[i].mass;
                acceleration_z += force * dz / planets[i].mass;
            }
        }

        planets[i].vx += acceleration_x * 0.01;
        planets[i].vy += acceleration_y * 0.01;
        planets[i].vz += acceleration_z * 0.01;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f) Velocity: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}