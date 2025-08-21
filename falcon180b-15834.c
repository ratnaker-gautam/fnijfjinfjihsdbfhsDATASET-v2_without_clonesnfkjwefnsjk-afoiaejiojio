//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define STEP 0.01
#define NUM_STEPS 1000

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

void apply_gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->m * p2->m / (r*r);
    p1->ax -= dx * f;
    p1->ay -= dy * f;
    p1->az -= dz * f;
    p2->ax += dx * f;
    p2->ay += dy * f;
    p2->az += dz * f;
}

void update_velocity(Planet *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

int main() {
    srand(time(NULL));
    Planet earth = {0, 0, 0, 0, 0, 0, 5.972e24, 0};
    Planet moon = {384401, 0, 0, 0, 0, 0, 7.3477e22, 0};
    init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_planet(&moon, 384401, 0, 0, 0, 0, 0, 7.3477e22);
    for (int i = 0; i < NUM_STEPS; i++) {
        apply_gravity(&earth, &moon);
        apply_gravity(&moon, &earth);
        update_velocity(&earth, STEP);
        update_velocity(&moon, STEP);
        update_position(&earth, STEP);
        update_position(&moon, STEP);
    }
    printf("Final position of Earth: (%lf, %lf, %lf)\n", earth.x, earth.y, earth.z);
    printf("Final position of Moon: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);
    return 0;
}