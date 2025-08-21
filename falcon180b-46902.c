//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define MIN_DIST 1e-10

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Planet;

void init_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = rand() % 100 - 50;
        planets[i].vy = rand() % 100 - 50;
        planets[i].vz = rand() % 100 - 50;
        planets[i].mass = rand() % 100 + 1;
    }
}

void calc_forces(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double fx = G * planets[i].mass * planets[j].mass / (r * r);
            double fy = G * planets[i].mass * planets[j].mass / (r * r);
            double fz = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx -= fx * dx / r;
            planets[i].vy -= fy * dy / r;
            planets[i].vz -= fz * dz / r;
            planets[j].vx += fx * dx / r;
            planets[j].vy += fy * dy / r;
            planets[j].vz += fz * dz / r;
        }
    }
}

void update_planets(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    srand(time(NULL));
    int num_planets = 10;
    Planet planets[num_planets];
    init_planets(planets, num_planets);

    while (1) {
        calc_forces(planets, num_planets);
        update_planets(planets, num_planets, 0.01);
        print_planets(planets, num_planets);
    }

    return 0;
}