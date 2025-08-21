//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265359

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void init(Planet *planet, double x, double y, double z, double vx, double vy, double vz, double mass) {
    planet->x = x;
    planet->y = y;
    planet->z = z;
    planet->vx = vx;
    planet->vy = vy;
    planet->vz = vz;
    planet->ax = 0;
    planet->ay = 0;
    planet->az = 0;
    planet->mass = mass;
}

void apply_gravity(Planet *a, Planet *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);

    double F = G * a->mass * b->mass / (r*r);

    a->ax -= dx * F;
    a->ay -= dy * F;
    a->az -= dz * F;

    b->ax += dx * F;
    b->ay += dy * F;
    b->az += dz * F;
}

void update(Planet *planet, double dt) {
    planet->vx += planet->ax * dt;
    planet->vy += planet->ay * dt;
    planet->vz += planet->az * dt;

    planet->ax = 0;
    planet->ay = 0;
    planet->az = 0;

    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

int main() {
    srand(time(NULL));

    Planet earth, moon;
    init(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init(&moon, 384400, 0, 0, -1022, 0, 0, 7.3477e22);

    double dt = 0.01;

    while(1) {
        apply_gravity(&earth, &moon);
        apply_gravity(&moon, &earth);

        update(&earth, dt);
        update(&moon, dt);

        printf("Earth: %f %f %f\n", earth.x, earth.y, earth.z);
        printf("Moon: %f %f %f\n", moon.x, moon.y, moon.z);
        printf("\n");

        usleep(100000); // Sleep for 100ms
    }

    return 0;
}