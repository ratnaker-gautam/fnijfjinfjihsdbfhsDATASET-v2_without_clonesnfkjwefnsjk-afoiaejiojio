//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

int main() {
    CelestialObject sun = {
        .mass = 1e30,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    CelestialObject earth = {
        .mass = 5.972e24,
        .x = 1.518e11,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    double dt = 0.01;
    double time = 0;

    while (time < 60) {
        // Calculate acceleration of each object due to gravity
        double ax_sun = -G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
        double ay_sun = -G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
        double az_sun = -G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);

        double ax_earth = -G * sun.mass / earth.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
        double ay_earth = -G * sun.mass / earth.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
        double az_earth = -G * sun.mass / earth.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);

        // Update positions and velocities of each object
        sun.x += sun.vx * dt;
        sun.y += sun.vy * dt;
        sun.z += sun.vz * dt;

        earth.x += earth.vx * dt;
        earth.y += earth.vy * dt;
        earth.z += earth.vz * dt;

        // Update time
        time += dt;
    }

    return 0;
}