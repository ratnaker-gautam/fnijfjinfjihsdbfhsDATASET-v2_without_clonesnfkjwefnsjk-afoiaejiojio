//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

int main() {
    // Define the celestial bodies
    CelestialBody sun = {
        .mass = 1e30,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    CelestialBody earth = {
        .mass = 5e24,
        .x = 1.5e11,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    CelestialBody moon = {
        .mass = 7.3e22,
        .x = 2.3e11,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    // Calculate the force of gravity between each pair of bodies
    double force_sun_earth = G * sun.mass * earth.mass / (earth.x - sun.x) * (earth.y - sun.y) * (earth.z - sun.z);
    double force_sun_moon = G * sun.mass * moon.mass / (moon.x - sun.x) * (moon.y - sun.y) * (moon.z - sun.z);
    double force_earth_moon = G * earth.mass * moon.mass / (moon.x - earth.x) * (moon.y - earth.y) * (moon.z - earth.z);

    // Apply the force of gravity to each body
    earth.vx += force_sun_earth * earth.mass / earth.mass;
    moon.vx += force_sun_moon * moon.mass / moon.mass;
    moon.vy += force_earth_moon * moon.mass / moon.mass;

    // Simulate the motion of the bodies
    for (int i = 0; i < 1000; i++) {
        earth.x += earth.vx * 0.01;
        earth.y += earth.vy * 0.01;
        moon.x += moon.vx * 0.01;
        moon.y += moon.vy * 0.01;

        printf("Earth's position: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
        printf("Moon's position: (%f, %f, %f)\n", moon.x, moon.y, moon.z);
    }

    return 0;
}