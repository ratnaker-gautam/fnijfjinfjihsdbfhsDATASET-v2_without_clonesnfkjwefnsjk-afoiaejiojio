//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void init_planet(Planet *planet, double x, double y, double z, double vx, double vy, double vz, double mass) {
    planet->x = x;
    planet->y = y;
    planet->z = z;
    planet->vx = vx;
    planet->vy = vy;
    planet->vz = vz;
    planet->mass = mass;
}

void apply_gravity(Planet *a, Planet *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double F = G * a->mass * b->mass / (r * r);
    double ax = F * dx / r;
    double ay = F * dy / r;
    double az = F * dz / r;
    a->ax -= ax;
    a->ay -= ay;
    a->az -= az;
    b->ax += ax;
    b->ay += ay;
    b->az += az;
}

void update_position(Planet *planet, double dt) {
    planet->vx += planet->ax * dt;
    planet->vy += planet->ay * dt;
    planet->vz += planet->az * dt;
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

int main() {
    srand(time(NULL));

    Planet earth, moon;
    init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_planet(&moon, 384400, 0, 0, 0, 0, 0, 7.3477e22);

    double dt = 0.01;
    int steps = 10000;

    for (int i = 0; i < steps; i++) {
        apply_gravity(&earth, &moon);
        apply_gravity(&moon, &earth);
        update_position(&earth, dt);
        update_position(&moon, dt);
    }

    printf("The moon's final position: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);

    return 0;
}