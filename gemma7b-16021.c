//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: romantic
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
    {"Venus", 0.81, -1.2, 0.0, 0.0, -0.1, 0.0, 0.0},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.105, 0.7, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Jupiter", 5.9e-3, -0.5, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.8e-3, -0.2, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 4.8e-3, 0.6, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 4.8e-3, 0.1, 0.0, 0.0, 0.0, 0.0, 0.0}
};

int main() {
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = planets[i].x * 1e6;
        planets[i].y = planets[i].y * 1e6;
        planets[i].z = planets[i].z * 1e6;
    }

    int num_steps = 10000;
    double time_step = 0.01;
    double time = 0.0;

    for (i = 0; i < num_steps; i++) {
        time += time_step;

        for (i = 0; i < NUM_PLANETS; i++) {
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

            planets[i].vx += ax * time_step;
            planets[i].vy += ay * time_step;
            planets[i].vz += az * time_step;

            planets[i].x += planets[i].vx * time_step;
            planets[i].y += planets[i].vy * time_step;
            planets[i].z += planets[i].vz * time_step;
        }
    }

    for (i = 0; i < NUM_PLANETS; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}