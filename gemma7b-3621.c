//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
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
    Planet earth = {"Earth", 5.972e24, 0, 0, 0, 0, 0, 0};
    Planet mars = {"Mars", 0.643e24, 0, 2.28e11, 0, 0, 0, 0};
    Planet sun = {"Sun", 1.989e30, 0, 0, 0, 0, 0, 0};

    double dt = 0.01;
    double time = 0;

    while (time < 60) {
        // Calculate acceleration of each planet due to gravity
        double ax_earth = G * mars.mass * (mars.x - earth.x) / earth.mass * earth.mass;
        double ay_earth = G * mars.mass * (mars.y - earth.y) / earth.mass * earth.mass;
        double az_earth = G * mars.mass * (mars.z - earth.z) / earth.mass * earth.mass;

        double ax_mars = G * earth.mass * (earth.x - mars.x) / mars.mass * mars.mass;
        double ay_mars = G * earth.mass * (earth.y - mars.y) / mars.mass * mars.mass;
        double az_mars = G * earth.mass * (earth.z - mars.z) / mars.mass * mars.mass;

        // Update position and velocity of each planet
        earth.x += earth.vx * dt;
        earth.y += earth.vy * dt;
        earth.z += earth.vz * dt;

        mars.x += mars.vx * dt;
        mars.y += mars.vy * dt;
        mars.z += mars.vz * dt;

        // Update time
        time += dt;
    }

    // Print final positions of planets
    printf("Earth: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
    printf("Mars: (%f, %f, %f)\n", mars.x, mars.y, mars.z);

    return 0;
}