//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define MASS_EARTH 5.972e24
#define RADIUS_EARTH 6371000

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <mass> <x> <y> <z>\n", argv[0]);
        return 1;
    }

    double mass = atof(argv[1]);
    double x = atof(argv[2]);
    double y = atof(argv[3]);
    double z = atof(argv[4]);

    Planet earth = {
        .mass = MASS_EARTH,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    Planet planet = {
        .mass = mass,
        .x = x,
        .y = y,
        .z = z,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    double dt = 0.01;
    double t = 0;

    while (1) {
        // Calculate the force between the two planets
        double dx = planet.x - earth.x;
        double dy = planet.y - earth.y;
        double dz = planet.z - earth.z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * earth.mass * planet.mass / (r * r);

        // Calculate the acceleration of the two planets
        double ax = f * dx / r;
        double ay = f * dy / r;
        double az = f * dz / r;

        // Update the velocities of the two planets
        planet.vx += ax * dt;
        planet.vy += ay * dt;
        planet.vz += az * dt;

        // Update the positions of the two planets
        planet.x += planet.vx * dt;
        planet.y += planet.vy * dt;
        planet.z += planet.vz * dt;

        // Print the positions of the two planets
        printf("%f %f %f\n", planet.x, planet.y, planet.z);

        // Update the time
        t += dt;
    }

    return 0;
}