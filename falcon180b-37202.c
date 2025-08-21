//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.674e-11
#define DAY 86400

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
    planet->mass = mass;
}

void update(Planet *planet, double dt) {
    double r, r2, r3, r4, r5;
    double ax, ay, az, fx, fy, fz;
    double v2 = planet->vx * planet->vx + planet->vy * planet->vy + planet->vz * planet->vz;
    r = sqrt(planet->x * planet->x + planet->y * planet->y + planet->z * planet->z);
    r2 = r * r;
    r3 = r2 * r;
    r4 = r3 * r;
    r5 = r4 * r;
    ax = -G * planet->mass * planet->x / r3;
    ay = -G * planet->mass * planet->y / r3;
    az = -G * planet->mass * planet->z / r3;
    fx = planet->vx * ax + planet->vy * ay + planet->vz * az;
    fy = planet->vy * ax + planet->vx * ay + planet->vz * az;
    fz = planet->vz * ax + planet->vx * ay + planet->vy * az;
    planet->vx += fx * dt;
    planet->vy += fy * dt;
    planet->vz += fz * dt;
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

void draw(Planet *planet) {
    double r, theta, phi;
    r = sqrt(planet->x * planet->x + planet->y * planet->y + planet->z * planet->z);
    theta = acos(planet->z / r);
    phi = atan2(sqrt(planet->x * planet->x + planet->y * planet->y), planet->z);
    printf("%.2f %.2f %.2f\n", r, theta * 180 / PI, phi * 180 / PI);
}

int main() {
    srand(time(NULL));
    Planet earth, moon, sun;
    init(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init(&moon, 384400, 0, 0, 0, 0, 0, 7.347e22);
    init(&sun, 0, 0, 0, 0, 0, 0, 1.9885e30);
    double dt = DAY / 1000.0;
    while (1) {
        update(&earth, dt);
        update(&moon, dt);
        update(&sun, dt);
        draw(&earth);
        draw(&moon);
        draw(&sun);
    }
    return 0;
}