//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double orbitalPeriod;
    double distanceFromSun;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 0.25, -0.25, 0.2, 88, 59.0},
    {"Venus", 0.81, -0.25, -0.25, 0.0, 225, 67.2},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 365, 93.0},
    {"Mars", 0.105, 0.75, -0.25, -0.2, 687, 248.0},
    {"Jupiter", 5.9, 1.5, 0.0, 0.0, 483, 520.0},
    {"Saturn", 0.95, 2.2, 0.0, 0.0, 900, 886.0},
    {"Uranus", 0.5, 3.5, 0.0, 0.0, 292, 1780.0},
    {"Neptune", 1.0, 4.8, 0.0, 0.0, 1610, 2450.0}
};

void updatePositions(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double t = planets[i].orbitalPeriod * 0.01;
        planets[i].x = planets[i].distanceFromSun * sin(t);
        planets[i].y = planets[i].distanceFromSun * cos(t);
    }
}

void updateVelocities(void) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx = planets[i].vx * 0.01;
        planets[i].vy = planets[i].vy * 0.01;
    }
}

int main() {
    int i;

    for (i = 0; i < 1000; i++) {
        updatePositions();
        updateVelocities();
    }

    for (i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}