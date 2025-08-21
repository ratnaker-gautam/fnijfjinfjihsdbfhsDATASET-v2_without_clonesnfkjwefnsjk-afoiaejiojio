//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double orbital_period;
    double distance_from_sun;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 0.24, -1.0, 0.2, 88, 59},
    {"Venus", 0.81, -0.02, 0.0, 0.0, 225, 67},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 365, 93},
    {"Mars", 0.105, 0.24, 0.0, 0.0, 687, 248},
    {"Jupiter", 5.9e-3, -0.86, 0.0, 0.0, 900, 520},
    {"Saturn", 5.8e-3, -1.86, 0.0, 0.0, 1200, 886},
    {"Uranus", 1.0e-3, -2.86, 0.0, 0.0, 1600, 1518},
    {"Neptune", 1.0e-3, -3.86, 0.0, 0.0, 1900, 2480}
};

void update_positions(double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = planets[i].distance_from_sun * cos(planets[i].vx * time);
        planets[i].y = planets[i].distance_from_sun * sin(planets[i].vx * time);
    }
}

void update_velocities(double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx = planets[i].orbital_period * sin(planets[i].vz * time);
        planets[i].vy = planets[i].orbital_period * cos(planets[i].vz * time);
    }
}

int main() {
    double time = 0.0;

    while (1) {
        update_positions(time);
        update_velocities(time);
        time += 0.01;

        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("%s: x = %.2f, y = %.2f\n", planets[i].name, planets[i].x, planets[i].y);
        }

        printf("\n");
    }

    return 0;
}