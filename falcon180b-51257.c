//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // number of planets
#define G 1 // gravitational constant

// structure for a planet
struct planet {
    double x, y, z, vx, vy, vz, mass;
};

void init(struct planet *p) {
    double r = sqrt(rand() % 100);
    p->x = r * cos(2 * M_PI * rand() / RAND_MAX);
    p->y = r * sin(2 * M_PI * rand() / RAND_MAX);
    p->z = rand() % 100;
    p->vx = (rand() % 200) - 100;
    p->vy = (rand() % 200) - 100;
    p->vz = (rand() % 200) - 100;
    p->mass = rand() % 100;
}

void move(struct planet *p) {
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
}

void force(struct planet *a, struct planet *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * a->mass * b->mass / (r * r);
    a->vx -= dx * f / r;
    a->vy -= dy * f / r;
    a->vz -= dz * f / r;
    b->vx += dx * f / r;
    b->vy += dy * f / r;
    b->vz += dz * f / r;
}

int main() {
    struct planet planets[N];
    for (int i = 0; i < N; i++) {
        init(planets + i);
    }
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < N - 1; i++) {
            for (int j = i + 1; j < N; j++) {
                force(planets + i, planets + j);
            }
        }
        for (int i = 0; i < N; i++) {
            move(planets + i);
        }
    }
    return 0;
}