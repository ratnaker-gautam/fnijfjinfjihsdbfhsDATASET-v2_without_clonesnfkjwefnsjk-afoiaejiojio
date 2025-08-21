//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} planet;

int main() {
    planet earth, mars, sun;

    earth.mass = 5.972e24;
    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = -6.371e6;

    mars.mass = 0.643e24;
    mars.x = 0.0;
    mars.y = 0.0;
    mars.z = -6.371e6;

    sun.mass = 1.989e30;
    sun.x = 0.0;
    sun.y = 0.0;
    sun.z = 0.0;

    sun.vx = 0.0;
    sun.vy = 0.0;
    sun.vz = 0.0;

    earth.vx = 0.0;
    earth.vy = 0.0;
    earth.vz = 0.02;

    mars.vx = 0.0;
    mars.vy = 0.0;
    mars.vz = 0.01;

    double t = 0.0;
    double dt = 0.001;

    while (t < 10) {
        double ax_sun = G * (earth.mass + mars.mass) * (sun.x - earth.x) / sun.mass / sun.mass;
        double ay_sun = G * (earth.mass + mars.mass) * (sun.y - earth.y) / sun.mass / sun.mass;
        double az_sun = G * (earth.mass + mars.mass) * (sun.z - earth.z) / sun.mass / sun.mass;

        double ax_earth = G * sun.mass * (earth.x - sun.x) / earth.mass / earth.mass;
        double ay_earth = G * sun.mass * (earth.y - sun.y) / earth.mass / earth.mass;
        double az_earth = G * sun.mass * (earth.z - sun.z) / earth.mass / earth.mass;

        double ax_mars = G * sun.mass * (mars.x - sun.x) / mars.mass / mars.mass;
        double ay_mars = G * sun.mass * (mars.y - sun.y) / mars.mass / mars.mass;
        double az_mars = G * sun.mass * (mars.z - sun.z) / mars.mass / mars.mass;

        sun.vx += ax_sun * dt;
        sun.vy += ay_sun * dt;
        sun.vz += az_sun * dt;

        earth.vx += ax_earth * dt;
        earth.vy += ay_earth * dt;
        earth.vz += az_earth * dt;

        mars.vx += ax_mars * dt;
        mars.vy += ay_mars * dt;
        mars.vz += az_mars * dt;

        t += dt;
    }

    return 0;
}