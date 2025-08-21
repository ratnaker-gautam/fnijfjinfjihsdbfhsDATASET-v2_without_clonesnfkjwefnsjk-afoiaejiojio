//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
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
    {"Mercury", 0.055, 0.2, 0, 0, 0, 0, 0},
    {"Venus", 0.81, -1.5, 0, 0, 0, 0, 0},
    {"Earth", 1, 0, 0, 0, 0, 0, 0},
    {"Mars", 0.105, 1.5, 0, 0, 0, 0, 0},
    {"Jupiter", 5.9e-3, -2.5, 0, 0, 0, 0, 0},
    {"Saturn", 5.8e-3, 0, 0, 0, 0, 0, 0},
    {"Uranus", 1.0e-3, 2.5, 0, 0, 0, 0, 0},
    {"Neptune", 1.0e-3, -1.5, 0, 0, 0, 0, 0},
    {"Pluto", 0.002, 2.2, 0, 0, 0, 0, 0}
};

void update_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
        planets[i].z += planets[i].vz * 0.01;
    }
}

void update_velocities() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx *= 0.99;
        planets[i].vy *= 0.99;
        planets[i].vz *= 0.99;
    }
}

int main() {
    for (int i = 0; i < 1000; i++) {
        update_positions();
        update_velocities();
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}