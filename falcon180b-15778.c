//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define DAY 86400000 // 1 day in milliseconds
#define PI 3.14159265358979323846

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

void update(Planet *sun, Planet *planet, double dt) {
    double dx = planet->x - sun->x;
    double dy = planet->y - sun->y;
    double dz = planet->z - sun->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double force = G * sun->mass * planet->mass / (r*r);
    planet->ax = force * dx / r;
    planet->ay = force * dy / r;
    planet->az = force * dz / r;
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
    srand(time(0));
    Planet sun, earth, moon;
    init(&sun, 0, 0, 0, 0, 0, 0, 1.9885e30);
    init(&earth, 1.496e11, 0, 0, 0, 29250, 0, 5.972e24);
    init(&moon, 384400, 0, 0, 0, 0, 0, 7.347e22);
    double dt = DAY / 1000;
    int count = 0;
    while (count < 100) {
        update(&sun, &earth, dt);
        update(&sun, &moon, dt);
        update(&earth, &moon, dt);
        print_planet(&sun);
        print_planet(&earth);
        print_planet(&moon);
        count++;
    }
    return 0;
}