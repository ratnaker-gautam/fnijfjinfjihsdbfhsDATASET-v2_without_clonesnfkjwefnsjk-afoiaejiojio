//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational Constant
#define DAY 24*60*60 // 1 day in seconds
#define YEAR 365*DAY // 1 year in seconds
#define AU 1.495e11 // 1 AU in meters

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void advance(Planet *p, double dt) {
    double r = sqrt(p->x*p->x + p->y*p->y + p->z*p->z);
    double force = G * p->mass / r / r;
    p->ax = force * p->x / r;
    p->ay = force * p->y / r;
    p->az = force * p->z / r;
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

double distance(Planet a, Planet b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dz = a.z - b.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

void solar_system(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i+1; j < num_planets; j++) {
            if (distance(planets[i], planets[j]) < 100) {
                planets[i].mass += planets[j].mass;
                planets[j].mass = 0;
            }
        }
        advance(&planets[i], dt);
    }
}

int main() {
    srand(time(NULL));
    Planet planets[9] = {
        {0, 0, 0, 0, 0, 1},
        {AU, 0, 0, 0, 0, 1},
        {2*AU, 0, 0, 0, 0, 1},
        {4*AU, 0, 0, 0, 0, 1},
        {5*AU, 7*AU, 0, 0, 0, 1},
        {10*AU, 0, 0, 0, 0, 1},
        {15*AU, 0, 0, 0, 0, 1},
        {20*AU, 0, 0, 0, 0, 1},
        {30*AU, 0, 0, 0, 0, 1}
    };
    solar_system(planets, 9, 1);
    return 0;
}