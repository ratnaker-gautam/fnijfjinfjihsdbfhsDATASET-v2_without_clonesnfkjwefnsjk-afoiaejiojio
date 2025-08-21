//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
    Planet planets[] = {
        {"Sun", 1e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.972e24, 1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 2.48e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.972e24, 5.201e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Saturn", 5.972e24, 9.540e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    for (int i = 0; i < 5; i++) {
        double acceleration_x = 0.0;
        double acceleration_y = 0.0;
        double acceleration_z = 0.0;

        for (int j = 0; j < 5; j++) {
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

    for (int i = 0; i < 5; i++) {
        printf("%s: (%f, %f, %f) velocity: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}