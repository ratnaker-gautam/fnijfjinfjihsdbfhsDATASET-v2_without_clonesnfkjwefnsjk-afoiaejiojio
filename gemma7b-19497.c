//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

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

int main() {
    Planet earth = {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    Planet sun = {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

    double dt = 0.01;
    double t = 0.0;

    while (t < 60.0) {
        // Calculate acceleration of each planet due to gravity
        double ax_earth = G * sun.mass * (sun.x - earth.x) / earth.mass * earth.mass;
        double ay_earth = G * sun.mass * (sun.y - earth.y) / earth.mass * earth.mass;
        double az_earth = G * sun.mass * (sun.z - earth.z) / earth.mass * earth.mass;

        double ax_sun = G * earth.mass * (earth.x - sun.x) / sun.mass * sun.mass;
        double ay_sun = G * earth.mass * (earth.y - sun.y) / sun.mass * sun.mass;
        double az_sun = G * earth.mass * (earth.z - sun.z) / sun.mass * sun.mass;

        // Update position and velocity of each planet
        earth.x += earth.vx * dt;
        earth.y += earth.vy * dt;
        earth.z += earth.vz * dt;

        sun.x += sun.vx * dt;
        sun.y += sun.vy * dt;
        sun.z += sun.vz * dt;

        // Update time
        t += dt;
    }

    // Print final positions of planets
    printf("Earth's position: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
    printf("Sun's position: (%f, %f, %f)\n", sun.x, sun.y, sun.z);

    return 0;
}