//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialBody {
    double mass;
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} CelestialBody;

void calculate_acceleration(CelestialBody *body) {
    double dx = body->x - body->ax;
    double dy = body->y - body->ay;
    double dz = body->z - body->az;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double acceleration = G * body->mass / distance * distance;

    body->ax = acceleration * dx / body->mass;
    body->ay = acceleration * dy / body->mass;
    body->az = acceleration * dz / body->mass;
}

int main() {
    CelestialBody earth = {
        .mass = 5.972e24,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0,
        .ax = 0,
        .ay = 0,
        .az = -9.81
    };

    CelestialBody moon = {
        .mass = 7.348e22,
        .x = 3.844e8,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0,
        .ax = 0,
        .ay = 0,
        .az = -1.62
    };

    calculate_acceleration(&earth);
    calculate_acceleration(&moon);

    printf("Earth's acceleration: (%f, %f, %f)\n", earth.ax, earth.ay, earth.az);
    printf("Moon's acceleration: (%f, %f, %f)\n", moon.ax, moon.ay, moon.az);

    return 0;
}