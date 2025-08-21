//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct Celestial_Object {
    char name;
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Celestial_Object;

Celestial_Object sun;
Celestial_Object planets[4];

void initialize_solar_system() {
    sun.name = 'S';
    sun.mass = 998000;
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;
    sun.vx = 0;
    sun.vy = 0;
    sun.vz = 0;

    planets[0].name = 'M';
    planets[0].mass = 5.9e24;
    planets[0].x = 1.518e11;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].vx = 0;
    planets[0].vy = 29.7e3;
    planets[0].vz = 0;

    planets[1].name = 'E';
    planets[1].mass = 5.9e24;
    planets[1].x = 2.28e11;
    planets[1].y = 0;
    planets[1].z = 0;
    planets[1].vx = 0;
    planets[1].vy = -24.0e3;
    planets[1].vz = 0;

    planets[2].name = 'T';
    planets[2].mass = 5.9e24;
    planets[2].x = 3.82e11;
    planets[2].y = 0;
    planets[2].z = 0;
    planets[2].vx = 0;
    planets[2].vy = -14.3e3;
    planets[2].vz = 0;

    planets[3].name = 'N';
    planets[3].mass = 5.9e24;
    planets[3].x = 5.20e11;
    planets[3].y = 0;
    planets[3].z = 0;
    planets[3].vx = 0;
    planets[3].vy = 10.1e3;
    planets[3].vz = 0;
}

void simulate_solar_system() {
    double time = 0;
    double dt = 0.01;

    while (time < 60) {
        // Calculate acceleration for each planet
        for (int i = 0; i < 4; i++) {
            double ax_x = (sun.mass - planets[i].mass) * (planets[i].x - sun.x) / sun.mass / planets[i].mass;
            double ax_y = (sun.mass - planets[i].mass) * (planets[i].y - sun.y) / sun.mass / planets[i].mass;
            double ax_z = (sun.mass - planets[i].mass) * (planets[i].z - sun.z) / sun.mass / planets[i].mass;

            planets[i].vx += ax_x * dt;
            planets[i].vy += ax_y * dt;
            planets[i].vz += ax_z * dt;
        }

        // Update positions and velocities of each planet
        for (int i = 0; i < 4; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }

        time += dt;
    }

    // Print final positions of planets
    for (int i = 0; i < 4; i++) {
        printf("%c: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    initialize_solar_system();
    simulate_solar_system();

    return 0;
}