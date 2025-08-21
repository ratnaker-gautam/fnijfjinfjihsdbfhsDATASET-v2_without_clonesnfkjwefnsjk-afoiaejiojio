//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67430e-11

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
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
        planets[i].m = rand() % 1000;
    }
}

void simulate(Planet planets[], int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i!= j) {
                double r = sqrt(pow(planets[i].x - planets[j].x, 2) + pow(planets[i].y - planets[j].y, 2) + pow(planets[i].z - planets[j].z, 2));
                double F = G * planets[i].m * planets[j].m / pow(r, 2);
                planets[i].ax += F * (planets[j].x - planets[i].x) / r;
                planets[i].ay += F * (planets[j].y - planets[i].y) / r;
                planets[i].az += F * (planets[j].z - planets[i].z) / r;
            }
        }
        planets[i].vx += planets[i].ax * dt;
        planets[i].vy += planets[i].ay * dt;
        planets[i].vz += planets[i].az * dt;
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    int num_planets = 9;
    Planet planets[num_planets];
    init_planets(planets, num_planets);

    double dt = 0.01;

    while (1) {
        simulate(planets, num_planets, dt);
        print_planets(planets, num_planets);
        sleep(1);
    }

    return 0;
}