//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67430e-11
#define DAY 86400
#define YEAR 31557600

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

void advance(Body *body, double dt) {
    body->vx += body->ax * dt;
    body->vy += body->ay * dt;
    body->vz += body->az * dt;

    body->x += body->vx * dt;
    body->y += body->vy * dt;
    body->z += body->vz * dt;
}

void gravity(Body *a, Body *b, double dt) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    double f = G * a->mass * b->mass / (r * r);

    double ax = f * dx / r;
    double ay = f * dy / r;
    double az = f * dz / r;

    a->ax -= ax;
    a->ay -= ay;
    a->az -= az;

    b->ax += ax;
    b->ay += ay;
    b->az += az;
}

int main() {
    srand(time(NULL));

    Body sun = {0, 0, 0, 0, 0, 0, 1};
    Body earth = {1, 0, 0, 0, 0, 0, 0.000003};
    Body moon = {1.5, 0, 0, 0, 0, 0, 0.0000001};

    double dt = DAY / 1000;

    while (1) {
        advance(&sun, dt);
        advance(&earth, dt);
        advance(&moon, dt);

        gravity(&sun, &earth, dt);
        gravity(&sun, &moon, dt);
        gravity(&earth, &moon, dt);

        printf("%.2f %.2f %.2f\n", earth.x, earth.y, earth.z);
        printf("%.2f %.2f %.2f\n", moon.x, moon.y, moon.z);

        usleep(100000);
    }

    return 0;
}