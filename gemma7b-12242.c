//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: distributed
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
    {"Mercury", 0.055, 0.25, 0.0, 0.0, 0.2, 0.0, 0.0},
    {"Venus", 0.81, 0.72, 0.0, 0.0, -0.1, 0.0, 0.0},
    {"Earth", 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.105, 1.52, 0.0, 0.0, -0.08, 0.0, 0.0},
    {"Jupiter", 5.9e-3, 5.20, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.8e-3, 9.54, 0.0, 0.0, -0.0, 0.0, 0.0},
    {"Uranus", 1.0e-3, 19.22, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 1.0e-3, 24.78, 0.0, 0.0, -0.0, 0.0, 0.0},
    {"Pluto", 1.3e-6, 39.5, 0.0, 0.0, 0.0, 0.0, 0.0}
};

void simulate_solar_system() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double dt = 0.01;
        double t = 0.0;
        while (t < 60.0) {
            double ax_x = (planets[i].vx * planets[i].mass) / planets[i].x;
            double ax_y = (planets[i].vy * planets[i].mass) / planets[i].y;
            double ax_z = (planets[i].vz * planets[i].mass) / planets[i].z;

            planets[i].vx += ax_x * dt;
            planets[i].vy += ax_y * dt;
            planets[i].vz += ax_z * dt;

            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;

            t += dt;
        }
    }
}

int main() {
    simulate_solar_system();

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}