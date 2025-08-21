//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DAY 86400 // Seconds in a day
#define YEAR 31557600 // Seconds in a year

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void advance(Planet *planet, double dt) {
    double r = sqrt(pow(planet->x, 2) + pow(planet->y, 2) + pow(planet->z, 2));
    double r3 = pow(r, 3);
    double force = G * planet->mass / r3;
    planet->ax = -force * planet->x / r;
    planet->ay = -force * planet->y / r;
    planet->az = -force * planet->z / r;
    planet->vx += planet->ax * dt;
    planet->vy += planet->ay * dt;
    planet->vz += planet->az * dt;
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

void print_planet(Planet *planet) {
    printf("%.2f %.2f %.2f\n", planet->x, planet->y, planet->z);
}

int main() {
    srand(time(NULL));

    Planet sun = {0, 0, 0, 0, 0, 0, 1};
    Planet earth = {1, 0, 0, 0, 0, 0, 5.972e24};
    Planet moon = {1.1, 0, 0, 0, 0, 0, 7.3477e22};

    double dt = DAY / 1000;

    while (1) {
        advance(&sun, dt);
        advance(&earth, dt);
        advance(&moon, dt);

        printf("Sun: ");
        print_planet(&sun);
        printf("Earth: ");
        print_planet(&earth);
        printf("Moon: ");
        print_planet(&moon);

        fflush(stdout);
        usleep(16667); // 60 fps
    }

    return 0;
}