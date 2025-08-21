//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, -2.21e11, -1.63e11, 48.0, 0.24, 0.0},
    {"Venus", 0.816, -2.06e11, -1.38e11, 3.58, 0.0, 0.0},
    {"Earth", 1.0, -1.52e11, -1.23e11, 0.0, 0.0, 0.0},
    {"Mars", 0.105, -1.36e11, -1.08e11, -2.45, 0.0, 0.0},
    {"Jupiter", 5.9e24, -5.76e11, -2.93e11, 0.1, 0.0, 0.0},
    {"Saturn", 5.8e24, -4.83e11, -2.42e11, 0.1, 0.0, 0.0},
    {"Uranus", 1.0e24, -3.77e11, -1.81e11, 0.1, 0.0, 0.0},
    {"Neptune", 1.0e24, -2.83e11, -1.30e11, 0.1, 0.0, 0.0},
    {"Pluto", 0.002, -2.20e11, -1.62e11, 0.0, 0.0, 0.0}
};

void simulate_solar_system(int num_steps) {
    for (int step = 0; step < num_steps; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            double ax = 0.0;
            double ay = 0.0;
            double az = 0.0;

            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double dx = planets[j].x - planets[i].x;
                    double dy = planets[j].y - planets[i].y;
                    double dz = planets[j].z - planets[i].z;

                    double distance = sqrt(dx * dx + dy * dy + dz * dz);

                    ax += (dx / distance) * planets[j].mass;
                    ay += (dy / distance) * planets[j].mass;
                    az += (dz / distance) * planets[j].mass;
                }
            }

            planets[i].vx += ax * 0.01;
            planets[i].vy += ay * 0.01;
            planets[i].vz += az * 0.01;

            planets[i].x += planets[i].vx * 0.01;
            planets[i].y += planets[i].vy * 0.01;
            planets[i].z += planets[i].vz * 0.01;
        }
    }
}

int main() {
    simulate_solar_system(10000);

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2e, y = %.2e, z = %.2e\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}