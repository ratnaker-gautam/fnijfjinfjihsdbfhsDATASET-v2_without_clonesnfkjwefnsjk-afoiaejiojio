//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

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

void simulate_solar_system(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double acceleration_x = planets[i].vy * planets[i].vz * planets[i].mass;
        double acceleration_y = planets[i].vx * planets[i].vz * planets[i].mass;
        double acceleration_z = -9.81 * planets[i].mass;

        planets[i].vx += acceleration_x * 0.01;
        planets[i].vy += acceleration_y * 0.01;
        planets[i].vz += acceleration_z * 0.01;

        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Sun", 998000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mercury", 0.055, -2.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Venus", 0.81, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.06, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.9e-3, -5.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Saturn", 0.6e-3, -2.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Uranus", 0.4e-3, 4.0, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    simulate_solar_system(planets);

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}