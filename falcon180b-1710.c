//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define DAY 86400
#define YEAR 31557600
#define PI 3.14159265359

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} planet;

planet sun;
planet earth;
planet moon;

int main() {
    srand(time(0));

    sun.mass = 1.989e30;
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;
    sun.vx = 0;
    sun.vy = 0;
    sun.vz = 0;

    earth.mass = 5.972e24;
    earth.x = 1.496e11;
    earth.y = 0;
    earth.z = 0;
    earth.vx = 0;
    earth.vy = 1.022e4;
    earth.vz = 0;

    moon.mass = 7.347e22;
    moon.x = 4.527e8;
    moon.y = 0;
    moon.z = 0;
    moon.vx = 0;
    moon.vy = 1.022e4;
    moon.vz = 0;

    double dt = DAY / 1000.0;

    while (1) {
        for (int i = 0; i < 3; i++) {
            sun.vx += (earth.x - sun.x) * G / pow(earth.x, 3);
            sun.vy += (earth.y - sun.y) * G / pow(earth.y, 3);
            sun.vz += (earth.z - sun.z) * G / pow(earth.z, 3);

            earth.vx += (sun.x - earth.x) * G / pow(earth.x, 3);
            earth.vy += (sun.y - earth.y) * G / pow(earth.y, 3);
            earth.vz += (sun.z - earth.z) * G / pow(earth.z, 3);

            moon.vx += (earth.x - moon.x) * G / pow(earth.x, 3);
            moon.vy += (earth.y - moon.y) * G / pow(earth.y, 3);
            moon.vz += (earth.z - moon.z) * G / pow(earth.z, 3);

            earth.x += earth.vx * dt;
            earth.y += earth.vy * dt;
            earth.z += earth.vz * dt;

            moon.x += moon.vx * dt;
            moon.y += moon.vy * dt;
            moon.z += moon.vz * dt;
        }

        printf("Sun: (%lf, %lf, %lf)\n", sun.x, sun.y, sun.z);
        printf("Earth: (%lf, %lf, %lf)\n", earth.x, earth.y, earth.z);
        printf("Moon: (%lf, %lf, %lf)\n\n", moon.x, moon.y, moon.z);

        fflush(stdout);
        sleep(1);
    }

    return 0;
}