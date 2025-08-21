//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67430e-11

typedef struct {
    double x, y, z;
} vector;

typedef struct {
    double m;
    vector v;
} body;

body sun, earth, moon;
double dt;
int n;

void init() {
    sun.m = 1.9885e30;
    sun.v.x = 0;
    sun.v.y = 0;
    sun.v.z = 0;

    earth.m = 5.972e24;
    earth.v.x = 29.78e3;
    earth.v.y = 0;
    earth.v.z = 0;

    moon.m = 7.347e22;
    moon.v.x = 29.78e3 + 1.022e3;
    moon.v.y = 0;
    moon.v.z = 0;

    dt = 86400; // 1 day
    n = 365; // 1 year
}

void force(body b1, body b2) {
    double r = sqrt(pow(b1.v.x - b2.v.x, 2) + pow(b1.v.y - b2.v.y, 2) + pow(b1.v.z - b2.v.z, 2));
    double F = G * b1.m * b2.m / pow(r, 2);
    b1.v.x -= F * b2.v.x / b2.m;
    b1.v.y -= F * b2.v.y / b2.m;
    b1.v.z -= F * b2.v.z / b2.m;
}

void update(int i) {
    if (i == n) {
        earth.v.x = 29.78e3;
        earth.v.y = 0;
        earth.v.z = 0;
    }

    for (int j = 0; j < 3; j++) {
        sun.v.x += dt * sun.v.x;
        sun.v.y += dt * sun.v.y;
        sun.v.z += dt * sun.v.z;

        earth.v.x += dt * earth.v.x;
        earth.v.y += dt * earth.v.y;
        earth.v.z += dt * earth.v.z;

        moon.v.x += dt * moon.v.x;
        moon.v.y += dt * moon.v.y;
        moon.v.z += dt * moon.v.z;
    }

    force(sun, earth);
    force(earth, moon);
}

void print(body b) {
    printf("%.2f %.2f %.2f\n", b.v.x, b.v.y, b.v.z);
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 3; j++) {
            update(i);
            print(sun);
            print(earth);
            print(moon);
        }
    }

    return 0;
}