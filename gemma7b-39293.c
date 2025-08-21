//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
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

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, -1.518e11, 2.56e11, 0, 48.0, 0, 0},
    {"Venus", 0.815, -1.236e11, 2.06e11, 0, 36.0, 0, 0},
    {"Earth", 1.0, 0, 0, 0, 0, 0, 0},
    {"Mars", 0.105, -1.026e11, 1.88e11, 0, 24.0, 0, 0},
    {"Jupiter", 5.9e24, -5.20e11, 1.51e11, 0, 13.0, 0, 0},
    {"Saturn", 5.8e24, -3.54e11, 1.43e11, 0, 9.0, 0, 0},
    {"Uranus", 1.0e24, -1.61e11, 2.51e11, 0, 6.0, 0, 0},
    {"Neptune", 1.0e24, -1.66e11, 2.45e11, 0, 4.0, 0, 0}
};

void simulate_solar_system() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double acceleration_x = (planets[i].vx * planets[i].mass) / planets[i].x;
        double acceleration_y = (planets[i].vy * planets[i].mass) / planets[i].y;
        double acceleration_z = (planets[i].vz * planets[i].mass) / planets[i].z;

        planets[i].vx += acceleration_x * 0.01;
        planets[i].vy += acceleration_y * 0.01;
        planets[i].vz += acceleration_z * 0.01;

        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;
    }
}

int main() {
    simulate_solar_system();

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f) (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}