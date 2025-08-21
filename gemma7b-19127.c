//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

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

Planet planets[NUM_PLANETS] = {
    {"Sun", 3e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mercury", 0.055, -1.52e11, 2.56e11, 0.0, 48.0, 0.0, 0.0},
    {"Venus", 0.815, -2.2e11, -6.76e11, 0.0, 24.0, 0.0, 0.0},
    {"Earth", 0.055, -2.01e11, -6.38e11, 0.0, 0.0, 29.7, 0.0},
    {"Mars", 0.048, -1.61e11, -6.83e11, 0.0, 24.0, 0.0, 0.0},
    {"Jupiter", 5.9e24, -5.20e11, -1.06e11, 0.0, 13.0, 0.0, 0.0},
    {"Saturn", 5.8e24, -5.82e11, -1.66e11, 0.0, 9.0, 0.0, 0.0},
    {"Uranus", 1.0e25, -8.11e11, -2.48e11, 0.0, 0.0, 2.5, 0.0},
    {"Neptune", 1.0e25, -8.82e11, -2.48e11, 0.0, 0.0, 1.2, 0.0}
};

void simulate_solar_system() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;

        double distance = sqrt(planets[i].x * planets[i].x + planets[i].y * planets[i].y + planets[i].z * planets[i].z);

        planets[i].vx *= distance;
        planets[i].vy *= distance;
        planets[i].vz *= distance;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f) velocity: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

int main() {
    simulate_solar_system();

    return 0;
}