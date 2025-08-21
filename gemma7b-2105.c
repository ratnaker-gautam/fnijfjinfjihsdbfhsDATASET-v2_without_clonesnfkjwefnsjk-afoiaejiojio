//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct CelestialObject {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

int main()
{
    CelestialObject sun, earth, moon;

    sun.mass = 1e30;
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;
    sun.vx = 0;
    sun.vy = 0;
    sun.vz = 0;

    earth.mass = 5.972e24;
    earth.x = 1.518e11;
    earth.y = 0;
    earth.z = 0;
    earth.vx = 0;
    earth.vy = 0;
    earth.vz = 0;

    moon.mass = 7.348e22;
    moon.x = 2.36e10;
    moon.y = 0;
    moon.z = 0;
    moon.vx = 0;
    moon.vy = 0;
    moon.vz = 0;

    double dt = 0.01;
    double t = 0;

    while (t < 60)
    {
        double ax_sun = -G * (earth.mass * (earth.x - sun.x) + moon.mass * (moon.x - sun.x)) / sun.mass;
        double ay_sun = -G * (earth.mass * (earth.y - sun.y) + moon.mass * (moon.y - sun.y)) / sun.mass;
        double az_sun = -G * (earth.mass * (earth.z - sun.z) + moon.mass * (moon.z - sun.z)) / sun.mass;

        double ax_earth = -G * (sun.mass * (sun.x - earth.x) + moon.mass * (moon.x - earth.x)) / earth.mass;
        double ay_earth = -G * (sun.mass * (sun.y - earth.y) + moon.mass * (sun.y - earth.y)) / earth.mass;
        double az_earth = -G * (sun.mass * (sun.z - earth.z) + moon.mass * (sun.z - earth.z)) / earth.mass;

        double ax_moon = -G * (sun.mass * (sun.x - moon.x) + earth.mass * (earth.x - moon.x)) / moon.mass;
        double ay_moon = -G * (sun.mass * (sun.y - moon.y) + earth.mass * (sun.y - moon.y)) / moon.mass;
        double az_moon = -G * (sun.mass * (sun.z - moon.z) + earth.mass * (sun.z - moon.z)) / moon.mass;

        sun.vx += ax_sun * dt;
        sun.vy += ay_sun * dt;
        sun.vz += az_sun * dt;

        earth.vx += ax_earth * dt;
        earth.vy += ay_earth * dt;
        earth.vz += az_earth * dt;

        moon.vx += ax_moon * dt;
        moon.vy += ay_moon * dt;
        moon.vz += az_moon * dt;

        t += dt;
    }

    return 0;
}