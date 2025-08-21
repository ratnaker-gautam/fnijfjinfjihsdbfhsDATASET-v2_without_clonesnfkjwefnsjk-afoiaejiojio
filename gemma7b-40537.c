//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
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
    double dx;
    double dy;
    double dz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Sun", 3.0e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mercury", 1.0e24, -5.9e11, 0.0, 0.0, 3.0e4, 0.0, 0.0},
    {"Venus", 4.8e24, -2.5e11, 0.0, 0.0, 2.4e4, 0.0, 0.0},
    {"Earth", 5.9e24, -1.5e11, 0.0, 0.0, 1.6e4, 0.0, 0.0},
    {"Mars", 0.6e24, -1.2e11, 0.0, 0.0, 1.6e4, 0.0, 0.0},
    {"Jupiter", 5.9e24, -5.2e11, 0.0, 0.0, 1.6e4, 0.0, 0.0},
    {"Saturn", 5.9e24, -2.6e11, 0.0, 0.0, 1.6e4, 0.0, 0.0},
    {"Uranus", 1.0e24, -1.3e11, 0.0, 0.0, 1.6e4, 0.0, 0.0}
};

void update_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].dx * 0.01;
        planets[i].y += planets[i].dy * 0.01;
        planets[i].z += planets[i].dz * 0.01;
    }
}

void update_velocities() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].dx *= 0.99;
        planets[i].dy *= 0.99;
        planets[i].dz *= 0.99;
    }
}

int main() {
    int year = 0;

    while (year < 10) {
        update_positions();
        update_velocities();

        year++;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s's position at year %d: (%.2lf, %.2lf, %.2lf)\n", planets[i].name, year, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}