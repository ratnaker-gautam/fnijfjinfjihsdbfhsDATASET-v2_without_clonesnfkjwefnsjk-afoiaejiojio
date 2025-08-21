//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: visionary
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
    {"Sun", 330000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mercury", 0.05, -2.0, 0.0, 0.0, 0.2, 0.0, 0.0},
    {"Venus", 0.8, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.1, 1.0, 0.0, 0.0, -0.05, 0.0, 0.0},
    {"Jupiter", 518, 2.0, 0.0, 0.0, -0.08, 0.0, 0.0},
    {"Saturn", 95, 1.0, 0.0, 0.0, -0.06, 0.0, 0.0},
    {"Uranus", 14, -2.0, 0.0, 0.0, -0.02, 0.0, 0.0},
    {"Neptune", 17, -1.0, 0.0, 0.0, -0.04, 0.0, 0.0}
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
        planets[i].vx += 0.001 * (planets[i].mass * planets[i].vx) / planets[i].mass;
        planets[i].vy += 0.001 * (planets[i].mass * planets[i].vy) / planets[i].mass;
        planets[i].vz += 0.001 * (planets[i].mass * planets[i].vz) / planets[i].mass;
    }
}

int main() {
    for (int i = 0; i < 1000; i++) {
        update_positions();
        update_velocities();
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}