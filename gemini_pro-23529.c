//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11
#define M_EARTH 5.972e24
#define M_MOON 7.348e22
#define R_EARTH 6.371e6
#define R_MOON 1.738e6

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} body_t;

int main() {
    body_t earth = {0, 0, 0, 0, 0, 0, M_EARTH};
    body_t moon = {R_EARTH + R_MOON, 0, 0, 0, 350, 0, M_MOON};

    double dt = 600;
    int i;

    for (i = 0; i < 10000; i++) {
        // Calculate the force between the Earth and the Moon
        double dx = moon.x - earth.x;
        double dy = moon.y - earth.y;
        double dz = moon.z - earth.z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * earth.m * moon.m / (r * r);

        // Update the acceleration of the Moon
        moon.vx += f * dx / moon.m * dt;
        moon.vy += f * dy / moon.m * dt;
        moon.vz += f * dz / moon.m * dt;

        // Update the position of the Moon
        moon.x += moon.vx * dt;
        moon.y += moon.vy * dt;
        moon.z += moon.vz * dt;

        // Print the position of the Moon
        printf("%lf %lf %lf\n", moon.x, moon.y, moon.z);
    }

    return 0;
}