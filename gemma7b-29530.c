//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define G 6.674e-11 // Gravitational constant

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

CelestialBody planets[5] = {
    {1e3, -1.5e11, 0, 0, 0, 0, 0},
    {1e3, -1.2e11, 0, 0, 0, 0, 0},
    {1e3, -9e10, 0, 0, 0, 0, 0},
    {1e3, -6e10, 0, 0, 0, 0, 0},
    {1e3, -3e10, 0, 0, 0, 0, 0}
};

void update_positions(void) {
    for (int i = 0; i < 5; i++) {
        planets[i].x += planets[i].vx * 0.1;
        planets[i].y += planets[i].vy * 0.1;
        planets[i].z += planets[i].vz * 0.1;
    }
}

void calculate_forces(void) {
    for (int i = 0; i < 5; i++) {
        double force_x = 0;
        double force_y = 0;
        double force_z = 0;

        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * planets[i].mass * planets[j].mass / distance * distance;

                force_x += force * dx / distance;
                force_y += force * dy / distance;
                force_z += force * dz / distance;
            }
        }

        planets[i].vx += force_x * 0.01;
        planets[i].vy += force_y * 0.01;
        planets[i].vz += force_z * 0.01;
    }
}

int main(void) {
    int time = 0;

    while (time < 1000) {
        update_positions();
        calculate_forces();
        time++;
    }

    return 0;
}