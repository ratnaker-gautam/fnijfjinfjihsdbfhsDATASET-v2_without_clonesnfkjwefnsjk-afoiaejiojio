//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 10
#define PLANET_MASS 10000
#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

Planet planets[NUM_PLANETS];
double dt = 0.01;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = rand() % 10 - 5;
        planets[i].vy = rand() % 10 - 5;
        planets[i].vz = rand() % 10 - 5;
        planets[i].mass = PLANET_MASS;
    }
}

void calculate_forces() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i!= j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * planets[i].mass * planets[j].mass / (r*r);
                planets[i].ax += dx/r * f;
                planets[i].ay += dy/r * f;
                planets[i].az += dz/r * f;
                planets[j].ax -= dx/r * f;
                planets[j].ay -= dy/r * f;
                planets[j].az -= dz/r * f;
            }
        }
        planets[i].vx += planets[i].ax * dt;
        planets[i].vy += planets[i].ay * dt;
        planets[i].vz += planets[i].az * dt;
        planets[i].ax = 0;
        planets[i].ay = 0;
        planets[i].az = 0;
    }
}

void update_positions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    init();
    while (1) {
        calculate_forces();
        update_positions();
        print_planets();
        printf("\n");
        fflush(stdout);
        sleep(1);
    }
    return 0;
}