//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double x, y, z, vx, vy, vz;
} Planet;

void generate_planets(Planet *planets, int num_planets) {
    int i;
    for (i = 0; i < num_planets; ++i) {
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].vx = (rand() % 100) - 50;
        planets[i].vy = (rand() % 100) - 50;
        planets[i].vz = (rand() % 100) - 50;
    }
}

void move_planets(Planet *planets, int num_planets, double dt) {
    int i;
    for (i = 0; i < num_planets; ++i) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets(Planet *planets, int num_planets) {
    int i;
    for (i = 0; i < num_planets; ++i) {
        printf("Planet %d: (%g, %g, %g)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    srand(time(NULL));
    int num_planets = 5;
    Planet planets[num_planets];
    generate_planets(planets, num_planets);
    double dt = 0.1;
    int num_steps = 100;

    while (num_steps-- > 0) {
        move_planets(planets, num_planets, dt);
        print_planets(planets, num_planets);
    }

    return 0;
}