//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOONS 100
#define MAX_STEPS 10000
#define PI 3.141592653589793

typedef struct {
    double x;
    double y;
    double z;
    double mass;
} Moon;

Moon moons[MAX_MOONS];
int num_moons;

void init_moons(void) {
    srand(time(NULL));
    for (int i = 0; i < MAX_MOONS; i++) {
        Moon* moon = &moons[i];
        moon->x = (double)rand() / RAND_MAX * 100;
        moon->y = (double)rand() / RAND_MAX * 100;
        moon->z = (double)rand() / RAND_MAX * 100;
        moon->mass = (double)rand() / RAND_MAX * 100;
    }
    num_moons = MAX_MOONS;
}

double calc_gravity(Moon* a, Moon* b) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dz = a->z - b->z;
    double d = sqrt(dx * dx + dy * dy + dz * dz);
    double g = (a->mass * b->mass) / (d * d * d);
    return g;
}

void update_moons(Moon* moons, int num_moons, double dt) {
    for (int i = 0; i < num_moons; i++) {
        for (int j = i + 1; j < num_moons; j++) {
            Moon* a = &moons[i];
            Moon* b = &moons[j];
            double g = calc_gravity(a, b);
            double dx = g * dt * a->x / b->mass;
            double dy = g * dt * a->y / b->mass;
            double dz = g * dt * a->z / b->mass;
            a->x += dx;
            a->y += dy;
            a->z += dz;
        }
    }
}

int main(void) {
    init_moons();
    srand(time(NULL));
    for (int i = 0; i < MAX_STEPS; i++) {
        update_moons(moons, num_moons, 0.01);
    }
    for (int i = 0; i < num_moons; i++) {
        printf("(%lf, %lf, %lf)\n", moons[i].x, moons[i].y, moons[i].z);
    }
    return 0;
}