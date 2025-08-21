//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: invasive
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
    double dx;
    double dy;
    double dz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, -2.56, 0, 0, 0, 0, 0, 0},
    {"Venus", 0.816, -1.66, 0, 0, 0, 0, 0, 0},
    {"Earth", 1, 0, 0, 0, 0, 0, 0, 0},
    {"Mars", 0.105, 0.62, 0, 0, 0, 0, 0, 0},
    {"Jupiter", 5.9e-3, -0.24, 0, 0, 0, 0, 0, 0},
    {"Saturn", 5.8e-3, -0.16, 0, 0, 0, 0, 0, 0},
    {"Uranus", 4.8e-3, 1.68, 0, 0, 0, 0, 0, 0},
    {"Neptune", 4.8e-3, 1.62, 0, 0, 0, 0, 0, 0},
    {"Pluto", 0.002, 2.28, 0, 0, 0, 0, 0, 0}
};

void simulate_solar_system() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].dx * 0.01;
        planets[i].y += planets[i].dy * 0.01;
        planets[i].z += planets[i].dz * 0.01;

        double distance = sqrt(planets[i].x * planets[i].x + planets[i].y * planets[i].y + planets[i].z * planets[i].z);
        planets[i].dx *= distance;
        planets[i].dy *= distance;
        planets[i].dz *= distance;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    simulate_solar_system();

    return 0;
}