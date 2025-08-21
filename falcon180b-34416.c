//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define DAY 86400

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Planet;

void init_planet(Planet *p, double x, double y, double z, double vx, double vy, double vz, double mass) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->mass = mass;
}

void update_planet(Planet *p, double dt) {
    double ax, ay, az;
    ax = 0;
    ay = 0;
    az = G * p->mass;
    p->vx += p->vx * dt + ax * dt;
    p->vy += p->vy * dt + ay * dt;
    p->vz += p->vz * dt + az * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

int main() {
    Planet earth, moon;
    init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_planet(&moon, 384400, 0, 0, -1022, 0, 0, 7.347e22);

    double dt = DAY / 1000.0;

    while (1) {
        update_planet(&earth, dt);
        update_planet(&moon, dt);
        printf("Earth position: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
        printf("Moon position: (%f, %f, %f)\n", moon.x, moon.y, moon.z);
        sleep(1);
    }

    return 0;
}