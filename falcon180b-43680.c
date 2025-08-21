//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az;
    double m;
} Planet;

void advance(Planet *p, double dt) {
    double r = sqrt(p->x*p->x + p->y*p->y + p->z*p->z);
    double F = G * p->m / r*r;
    p->ax = -F*p->x/r;
    p->ay = -F*p->y/r;
    p->az = -F*p->z/r;
    p->vx += p->ax*dt;
    p->vy += p->ay*dt;
    p->vz += p->az*dt;
    p->x += p->vx*dt;
    p->y += p->vy*dt;
    p->z += p->vz*dt;
}

int main() {
    srand(time(0));
    Planet sun = {0, 0, 0, 0, 0, 0, 1, 0, 0};
    Planet mercury = {5.8, 0, 0, 0, 0, 0, 1e-6, 0, 0};
    Planet venus = {10.8, 0, 0, 0, 0, 0, 0.815, 0, 0};
    Planet earth = {15.0, 0, 0, 0, 0, 0, 5.976e24, 0, 0};
    Planet mars = {22.8, 0, 0, 0, 0, 0, 6.4185e23, 0, 0};
    Planet jupiter = {52.6, 0, 0, 0, 0, 0, 1.898e27, 0, 0};
    Planet saturn = {95.2, 0, 0, 0, 0, 0, 5.688e26, 0, 0};
    Planet uranus = {178.4, 0, 0, 0, 0, 0, 8.686e25, 0, 0};
    Planet neptune = {279.6, 0, 0, 0, 0, 0, 1.024e26, 0, 0};

    double dt = DAY/1000;
    for (int i = 0; i < 100000; i++) {
        advance(&sun, dt);
        advance(&mercury, dt);
        advance(&venus, dt);
        advance(&earth, dt);
        advance(&mars, dt);
        advance(&jupiter, dt);
        advance(&saturn, dt);
        advance(&uranus, dt);
        advance(&neptune, dt);
    }

    return 0;
}