//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define MAX_PLANETS 100
#define MAX_STEPS 1000
#define STEP_SIZE 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} planet;

planet planets[MAX_PLANETS];
int num_planets;

void init() {
    srand(time(NULL));
    num_planets = rand() % MAX_PLANETS + 1;
    for (int i = 0; i < num_planets; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = rand() % 10 - 5;
        planets[i].vy = rand() % 10 - 5;
        planets[i].vz = rand() % 10 - 5;
        planets[i].mass = rand() % 1000 + 1;
    }
}

void calculate_forces() {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / r / r;
            planets[i].ax -= dx * f;
            planets[i].ay -= dy * f;
            planets[i].az -= dz * f;
            planets[j].ax += dx * f;
            planets[j].ay += dy * f;
            planets[j].az += dz * f;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * STEP_SIZE;
        planets[i].y += planets[i].vy * STEP_SIZE;
        planets[i].z += planets[i].vz * STEP_SIZE;
        planets[i].vx += planets[i].ax * STEP_SIZE;
        planets[i].vy += planets[i].ay * STEP_SIZE;
        planets[i].vz += planets[i].az * STEP_SIZE;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    init();
    for (int step = 0; step < MAX_STEPS; step++) {
        calculate_forces();
        update_positions();
        if (step % 100 == 0) {
            print_planets();
        }
    }
    return 0;
}