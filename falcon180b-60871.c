//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 1000
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double mass;
} Planet;

void init_planet(Planet *p, double x, double y, double z, double mass) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = 0;
    p->vy = 0;
    p->vz = 0;
    p->mass = mass;
}

void apply_gravity(Planet *a, Planet *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = GRAVITY_CONSTANT * a->mass * b->mass / (r*r);
    a->vx -= f*dx/r;
    a->vy -= f*dy/r;
    a->vz -= f*dz/r;
    b->vx += f*dx/r;
    b->vy += f*dy/r;
    b->vz += f*dz/r;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx*dt;
    p->y += p->vy*dt;
    p->z += p->vz*dt;
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    int num_planets = rand() % MAX_PLANETS;

    for (int i = 0; i < num_planets; i++) {
        double x = rand() % 1000 - 500;
        double y = rand() % 1000 - 500;
        double z = rand() % 1000 - 500;
        double mass = rand() % 1000;

        init_planet(&planets[i], x, y, z, mass);
    }

    while (1) {
        for (int i = 0; i < num_planets; i++) {
            for (int j = i+1; j < num_planets; j++) {
                apply_gravity(&planets[i], &planets[j]);
            }
        }

        for (int i = 0; i < num_planets; i++) {
            update_position(&planets[i], TIME_STEP);
        }
    }

    return 0;
}