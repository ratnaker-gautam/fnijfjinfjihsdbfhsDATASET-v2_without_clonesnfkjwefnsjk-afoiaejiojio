//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
} Planet;

void init_planet(Planet *p, double x, double y, double z, double vx, double vy, double vz, double m) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->m = m;
}

void print_planet(Planet p) {
    printf("%.2f %.2f %.2f\n", p.x, p.y, p.z);
}

void apply_gravity(Planet *a, Planet *b) {
    double r = sqrt(pow(b->x - a->x, 2) + pow(b->y - a->y, 2) + pow(b->z - a->z, 2));
    double F = G * a->m * b->m / pow(r, 2);

    a->ax -= F * (b->x - a->x) / r;
    a->ay -= F * (b->y - a->y) / r;
    a->az -= F * (b->z - a->z) / r;

    b->ax += F * (a->x - b->x) / r;
    b->ay += F * (a->y - b->y) / r;
    b->az += F * (a->z - b->z) / r;
}

void update_velocity(Planet *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;

    p->ax = 0;
    p->ay = 0;
    p->az = 0;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

int main() {
    srand(time(NULL));

    int n = 10;
    Planet planets[n];

    for (int i = 0; i < n; i++) {
        double m = rand() % 1000 + 1;
        init_planet(&planets[i], rand() % 1000 - 500, rand() % 1000 - 500, rand() % 1000 - 500, rand() % 10 - 5, rand() % 10 - 5, rand() % 10 - 5, m);
    }

    while (1) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                apply_gravity(&planets[i], &planets[j]);
            }
            update_velocity(&planets[i], 0.01);
            update_position(&planets[i], 0.01);
        }

        for (int i = 0; i < n; i++) {
            print_planet(planets[i]);
        }
    }

    return 0;
}