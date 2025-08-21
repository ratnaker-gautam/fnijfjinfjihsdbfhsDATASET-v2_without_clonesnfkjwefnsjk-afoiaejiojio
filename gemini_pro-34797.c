//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: surprised
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    Planet earth = {5.972e24, 0, 0, 0, 0, 0, 0};
    Planet moon = {7.348e22, 3.844e8, 0, 0, 0, 1200, 0};
    Planet mars = {6.417e23, 2.279e11, 0, 0, 0, 0, -240};
    Planet jupiter = {1.899e27, 7.785e11, 0, 0, 0, 0, 13000};
    Planet saturn = {5.685e26, 1.433e12, 0, 0, 0, 0, 9000};

    double dt = 3600; // 1 hour

    for (int i = 0; i < 100000; i++) {
        // Calculate the force on each planet due to every other planet
        for (int j = 0; j < 4; j++) {
            Planet* planet1 = &earth;
            Planet* planet2 = &moon;
            if (j == 1) {
                planet1 = &moon;
                planet2 = &mars;
            }
            else if (j == 2) {
                planet1 = &mars;
                planet2 = &jupiter;
            }
            else if (j == 3) {
                planet1 = &jupiter;
                planet2 = &saturn;
            }

            double dx = planet2->x - planet1->x;
            double dy = planet2->y - planet1->y;
            double dz = planet2->z - planet1->z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            double force = G * planet1->mass * planet2->mass / (r * r);

            planet1->vx += force * dx / r * dt / planet1->mass;
            planet1->vy += force * dy / r * dt / planet1->mass;
            planet1->vz += force * dz / r * dt / planet1->mass;
        }

        // Update the position of each planet
        earth.x += earth.vx * dt;
        earth.y += earth.vy * dt;
        earth.z += earth.vz * dt;

        moon.x += moon.vx * dt;
        moon.y += moon.vy * dt;
        moon.z += moon.vz * dt;

        mars.x += mars.vx * dt;
        mars.y += mars.vy * dt;
        mars.z += mars.vz * dt;

        jupiter.x += jupiter.vx * dt;
        jupiter.y += jupiter.vy * dt;
        jupiter.z += jupiter.vz * dt;

        saturn.x += saturn.vx * dt;
        saturn.y += saturn.vy * dt;
        saturn.z += saturn.vz * dt;
    }

    printf("Earth's final position: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
    printf("Moon's final position: (%f, %f, %f)\n", moon.x, moon.y, moon.z);
    printf("Mars' final position: (%f, %f, %f)\n", mars.x, mars.y, mars.z);
    printf("Jupiter's final position: (%f, %f, %f)\n", jupiter.x, jupiter.y, jupiter.z);
    printf("Saturn's final position: (%f, %f, %f)\n", saturn.x, saturn.y, saturn.z);

    return 0;
}