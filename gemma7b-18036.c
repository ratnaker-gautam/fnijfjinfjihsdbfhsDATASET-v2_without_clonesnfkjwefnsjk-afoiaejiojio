//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: unmistakable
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
    double vx;
    double vy;
    double vz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, -1.5, 0.0, 0.0, 0.2, 0.0, 0.0},
    {"Venus", 0.81, -1.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.105, 0.5, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Jupiter", 5.9e-3, -0.5, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.8e-3, -0.2, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 1.0e-3, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 1.0e-3, 0.0, 0.0, -1.0, 0.0, 0.0, 0.0}
};

void update_planets(double dt) {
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

        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;
        planets[i].vz += az * dt;

        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    double dt = 0.01;

    for (int i = 0; i < 10000; i++) {
        update_planets(dt);
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}