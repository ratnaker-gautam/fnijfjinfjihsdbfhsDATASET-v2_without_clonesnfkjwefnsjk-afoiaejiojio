//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define T 1.0
#define STEP 0.01
#define PLANET_COUNT 5
#define PLANET_MASS 1.0
#define PLANET_RADIUS 0.5
#define PLANET_VELOCITY 0.0

typedef struct Planet {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
    int id;
} Planet;

void update_acceleration(Planet *p1, Planet *p2) {
    double r = sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2) + pow(p1->z - p2->z, 2));
    double f = G * PLANET_MASS * PLANET_MASS / pow(r, 2);
    p1->ax += f * (p2->x - p1->x) / r;
    p1->ay += f * (p2->y - p1->y) / r;
    p1->az += f * (p2->z - p1->z) / r;
    p2->ax -= f * (p1->x - p2->x) / r;
    p2->ay -= f * (p1->y - p2->y) / r;
    p2->az -= f * (p1->z - p2->z) / r;
}

void update_velocity(Planet *p) {
    p->vx += p->ax * STEP;
    p->vy += p->ay * STEP;
    p->vz += p->az * STEP;
}

void update_position(Planet *p) {
    p->x += p->vx * STEP;
    p->y += p->vy * STEP;
    p->z += p->vz * STEP;
}

int main() {
    Planet planets[PLANET_COUNT];
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].id = i;
        planets[i].x = (double)rand() / RAND_MAX * 100;
        planets[i].y = (double)rand() / RAND_MAX * 100;
        planets[i].z = (double)rand() / RAND_MAX * 100;
        planets[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vz = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].mass = PLANET_MASS;
    }

    for (int t = 0; t < T; t++) {
        for (int i = 0; i < PLANET_COUNT; i++) {
            for (int j = i + 1; j < PLANET_COUNT; j++) {
                update_acceleration(&planets[i], &planets[j]);
            }
            update_velocity(&planets[i]);
            update_position(&planets[i]);
        }
        for (int i = 0; i < PLANET_COUNT; i++) {
            printf("Planet %d: (%lf, %lf, %lf)\n", i, planets[i].x, planets[i].y, planets[i].z);
        }
        printf("\n");
    }

    return 0;
}