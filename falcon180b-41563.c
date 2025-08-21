//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define AU 149.6e9

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} planet;

void init_planet(planet *p, double x, double y, double z, double vx, double vy, double vz, double mass) {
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

void update_acceleration(planet *p1, planet *p2) {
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

void update_velocity(planet *p) {
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

void update_position(planet *p) {
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
}

int main() {
    srand(time(NULL));
    planet earth, moon;
    init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_planet(&moon, 384.4e3, 0, 0, 0, 0, 0, 7.347e22);
    double dt = 3600;
    int steps = 86400 / dt;
    for(int i=0; i<steps; i++) {
        update_acceleration(&earth, &moon);
        update_acceleration(&moon, &earth);
        update_velocity(&earth);
        update_velocity(&moon);
        update_position(&earth);
        update_position(&moon);
    }
    printf("Hello, world!\n");
    return 0;
}