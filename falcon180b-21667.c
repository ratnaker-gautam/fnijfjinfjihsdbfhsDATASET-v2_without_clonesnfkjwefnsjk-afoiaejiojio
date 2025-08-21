//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define DAY 86400
#define YEAR 31557600
#define AU 149597870.7

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void advance(Planet *planet, double dt) {
    double r = sqrt(planet->x*planet->x + planet->y*planet->y + planet->z*planet->z);
    double r2 = r*r;
    double r3 = r2*r;
    double F = G * planet->mass / r2;
    planet->ax = F*planet->x / r3;
    planet->ay = F*planet->y / r3;
    planet->az = F*planet->z / r3;
    planet->vx += planet->ax*dt;
    planet->vy += planet->ay*dt;
    planet->vz += planet->az*dt;
    planet->x += planet->vx*dt;
    planet->y += planet->vy*dt;
    planet->z += planet->vz*dt;
}

int main() {
    Planet sun = {0, 0, 0, 0, 0, 0, 1};
    Planet earth = {AU, 0, 0, 0, 0, 0, 1};
    Planet moon = {1.5*AU, 0, 0, 0, 0, 0, 1e-3};

    double dt = DAY/1000.0;

    while (1) {
        advance(&sun, dt);
        advance(&earth, dt);
        advance(&moon, dt);
        printf("%.3f %.3f %.3f\n", earth.x, earth.y, earth.z);
        fflush(stdout);
        usleep(1000000);
    }

    return 0;
}