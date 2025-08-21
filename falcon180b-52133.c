//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} planet;

void init(planet *p, double x, double y, double z, double vx, double vy, double vz, double mass) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->ax = 0;
    p->ay = 0;
    p->az = 0;
    p->mass = mass;
}

void force(planet *p1, planet *p2) {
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

void update(planet *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
    p->ax = 0;
    p->ay = 0;
    p->az = 0;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

void output(planet *p) {
    printf("%f %f %f\n", p->x, p->y, p->z);
}

int main() {
    srand(time(NULL));
    planet sun, earth;
    init(&sun, 0, 0, 0, 0, 0, 0, 1);
    init(&earth, 1, 0, 0, 0, 30, 0, 1e-6);
    while (1) {
        force(&sun, &earth);
        force(&earth, &sun);
        update(&sun, 1);
        update(&earth, 1);
        output(&sun);
        output(&earth);
    }
    return 0;
}