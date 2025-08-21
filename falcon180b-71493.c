//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} planet;

planet sun, earth, moon;

void init() {
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;
    sun.vx = 0;
    sun.vy = 0;
    sun.vz = 0;
    sun.ax = 0;
    sun.ay = 0;
    sun.az = 0;
    sun.mass = 1.9885e30;

    earth.x = 1.496e11;
    earth.y = 0;
    earth.z = 0;
    earth.vx = 29.78e3;
    earth.vy = 0;
    earth.vz = 0;
    earth.ax = 0;
    earth.ay = 0;
    earth.az = 0;
    earth.mass = 5.972e24;

    moon.x = 3.844e8;
    moon.y = 0;
    moon.z = 0;
    moon.vx = 29.78e3;
    moon.vy = 0;
    moon.vz = 0;
    moon.ax = 0;
    moon.ay = 0;
    moon.az = 0;
    moon.mass = 7.3477e22;
}

void calc_forces(planet *p1, planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->ax -= dx * f;
    p1->ay -= dy * f;
    p1->az -= dz * f;
    p2->ax += dx * f;
    p2->ay += dy * f;
    p2->az += dz * f;
}

void update_position(planet *p) {
    p->vx += p->ax * DAY;
    p->vy += p->ay * DAY;
    p->vz += p->az * DAY;
    p->ax = 0;
    p->ay = 0;
    p->az = 0;
    p->x += p->vx * DAY;
    p->y += p->vy * DAY;
    p->z += p->vz * DAY;
}

void simulate() {
    init();

    int i;
    for (i = 0; i < 365; i++) {
        calc_forces(&sun, &earth);
        calc_forces(&sun, &moon);
        calc_forces(&earth, &moon);
        update_position(&sun);
        update_position(&earth);
        update_position(&moon);
    }
}

int main() {
    simulate();
    return 0;
}