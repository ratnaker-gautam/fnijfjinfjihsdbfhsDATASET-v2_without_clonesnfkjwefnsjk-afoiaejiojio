//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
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
        {"Mercury", 0.055e-3, -1.5e11, 2.5e11, 0.0, -2.4e3, 0.0, 0.0},
        {"Venus", 0.81e-3, -2.2e11, 0.0, 0.0, -0.03e3, 0.0, 0.0},
        {"Earth", 5.97e24, -1.5e11, 2.5e11, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.64e24, -2.0e11, 0.0, 0.0, -0.01e3, 0.0, 0.0}
    };

    for (int i = 0; i < 5; i++) {
        double acceleration_x = 0.0;
        double acceleration_y = 0.0;
        double acceleration_z = 0.0;

        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double distance_x = planets[j].x - planets[i].x;
                double distance_y = planets[j].y - planets[i].y;
                double distance_z = planets[j].z - planets[i].z;

                double distance = sqrt(distance_x * distance_x + distance_y * distance_y + distance_z * distance_z);

                double force = G * planets[j].mass * planets[i].mass / distance * distance;

                acceleration_x += force * distance_x / planets[i].mass;
                acceleration_y += force * distance_y / planets[i].mass;
                acceleration_z += force * distance_z / planets[i].mass;
            }
        }

        planets[i].vx += acceleration_x * 0.01;
        planets[i].vy += acceleration_y * 0.01;
        planets[i].vz += acceleration_z * 0.01;
    }

    for (int i = 0; i < 5; i++) {
        printf("%s: (%f, %f, %f), (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}