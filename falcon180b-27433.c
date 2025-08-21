//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 8
#define GRAVITY 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

typedef struct planet {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} planet_t;

planet_t planets[NUM_PLANETS] = {
    {0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 1},
    {2, 0, 0, 2, 0, 0, 1},
    {3, 0, 0, 3, 0, 0, 1},
    {4, 0, 0, 4, 0, 0, 1},
    {5, 0, 0, 5, 0, 0, 1},
    {6, 0, 0, 6, 0, 0, 1},
    {7, 0, 0, 7, 0, 0, 1}
};

void update_acceleration(planet_t *p1, planet_t *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = GRAVITY * p1->mass * p2->mass / (r*r);
    p1->ax += dx * f;
    p1->ay += dy * f;
    p1->az += dz * f;
    p2->ax -= dx * f;
    p2->ay -= dy * f;
    p2->az -= dz * f;
}

void update_velocity(planet_t *p) {
    p->vx += p->ax * 1;
    p->vy += p->ay * 1;
    p->vz += p->az * 1;
    p->ax = p->ay = p->az = 0;
}

void update_position(planet_t *p) {
    p->x += p->vx * 1;
    p->y += p->vy * 1;
    p->z += p->vz * 1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = rand() % 1000 + 1;
    }
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i+1; j < NUM_PLANETS; j++) {
            update_acceleration(&planets[i], &planets[j]);
        }
    }
    for (int i = 0; i < NUM_PLANETS; i++) {
        update_velocity(&planets[i]);
        update_position(&planets[i]);
    }
    return 0;
}