//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PLANET_COUNT 10
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.01

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double mass;
} Planet;

void initPlanets() {
    srand(time(NULL));
    Planet planets[PLANET_COUNT];
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = (rand() % 100 - 50) / 100.0;
        planets[i].vy = (rand() % 100 - 50) / 100.0;
        planets[i].vz = (rand() % 100 - 50) / 100.0;
        planets[i].mass = rand() % 1000 + 1;
    }
}

void printPlanets(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Planet %d: (%f, %f, %f) - Mass: %f\n", i + 1, planets[i].x, planets[i].y, planets[i].z, planets[i].mass);
    }
}

void calculateForces(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = GRAVITY_CONSTANT * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx -= force * dx / r;
            planets[i].vy -= force * dy / r;
            planets[i].vz -= force * dz / r;
            planets[j].vx += force * dx / r;
            planets[j].vy += force * dy / r;
            planets[j].vz += force * dz / r;
        }
    }
}

void updatePlanets(Planet planets[], int count, double dt) {
    for (int i = 0; i < count; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    initPlanets();
    Planet planets[PLANET_COUNT];
    int count = PLANET_COUNT;
    while (count > 1) {
        printPlanets(planets, count);
        calculateForces(planets, count);
        updatePlanets(planets, count, TIME_STEP);
        count = 0;
        for (int i = 0; i < PLANET_COUNT; i++) {
            if (planets[i].mass > 0) {
                count++;
            }
        }
    }
    return 0;
}