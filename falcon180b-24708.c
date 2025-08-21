//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.67430e-11
#define DAY 86400

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
} Planet;

void init(Planet planet, double mass, double x, double y, double z, double vx, double vy, double vz) {
    planet.m = mass;
    planet.x = x;
    planet.y = y;
    planet.z = z;
    planet.vx = vx;
    planet.vy = vy;
    planet.vz = vz;
}

void print_planet(Planet planet) {
    printf("%.2f %.2f %.2f\n", planet.x, planet.y, planet.z);
}

void advance(Planet planet, double dt) {
    double r = sqrt(pow(planet.x, 2) + pow(planet.y, 2) + pow(planet.z, 2));
    double r3 = r * r * r;
    double F = G * planet.m * planet.m / pow(r3, 2);
    planet.ax = -F * planet.x / r3;
    planet.ay = -F * planet.y / r3;
    planet.az = -F * planet.z / r3;
    planet.vx += planet.ax * dt;
    planet.vy += planet.ay * dt;
    planet.vz += planet.az * dt;
    planet.x += planet.vx * dt;
    planet.y += planet.vy * dt;
    planet.z += planet.vz * dt;
}

int main() {
    srand(time(0));

    Planet earth;
    init(earth, 5.972e24, 0, 0, 0, 0, 0, 0);

    Planet moon;
    init(moon, 7.347e22, 384400, 0, 0, 0, 0, 0);

    double dt = DAY / 1000;

    for (int i = 0; i < 10000; i++) {
        advance(earth, dt);
        advance(moon, dt);
        printf("Earth: ");
        print_planet(earth);
        printf("Moon: ");
        print_planet(moon);
        printf("\n");
    }

    return 0;
}