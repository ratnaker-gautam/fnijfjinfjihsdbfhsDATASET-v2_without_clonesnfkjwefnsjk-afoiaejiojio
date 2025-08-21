//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.1415926535
#define G 6.674e-11

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void init_planets(Planet planets[], int num_planets) {
    srand(time(NULL));
    for (int i = 0; i < num_planets; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = (rand() % 100 - 50) / 100.0;
        planets[i].vy = (rand() % 100 - 50) / 100.0;
        planets[i].vz = (rand() % 100 - 50) / 100.0;
        planets[i].mass = rand() % 1000;
    }
}

void calculate_forces(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].ax -= dx * f;
            planets[i].ay -= dy * f;
            planets[i].az -= dz * f;
            planets[j].ax += dx * f;
            planets[j].ay += dy * f;
            planets[j].az += dz * f;
        }
    }
}

void update_positions(Planet planets[], int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void draw_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f, %f) Mass: %d\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].mass);
    }
}

int main() {
    int num_planets = 9;
    Planet planets[num_planets];
    init_planets(planets, num_planets);
    while (1) {
        calculate_forces(planets, num_planets);
        update_positions(planets, num_planets, 0.01);
        draw_planets(planets, num_planets);
    }
    return 0;
}