//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double mass;
} Planet;

void initPlanets(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x = (double)rand() / RAND_MAX * 1000 - 500;
        planets[i].y = (double)rand() / RAND_MAX * 1000 - 500;
        planets[i].z = (double)rand() / RAND_MAX * 1000 - 500;
        planets[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vz = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].mass = (double)rand() / RAND_MAX * 1000;
    }
}

void printPlanets(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%f, %f, %f) Mass: %f\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].mass);
    }
}

void calculateForces(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            double forceMagnitude = G * planets[i].mass * planets[j].mass / pow(r, 2);

            double forceX = forceMagnitude * dx / r;
            double forceY = forceMagnitude * dy / r;
            double forceZ = forceMagnitude * dz / r;

            planets[i].vx -= forceX;
            planets[i].vy -= forceY;
            planets[i].vz -= forceZ;

            planets[j].vx += forceX;
            planets[j].vy += forceY;
            planets[j].vz += forceZ;
        }
    }
}

void updatePositions(Planet planets[], int numPlanets, double dt) {
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    srand(time(NULL));

    int numPlanets = 10;
    Planet planets[numPlanets];

    initPlanets(planets, numPlanets);

    while (1) {
        printPlanets(planets, numPlanets);
        calculateForces(planets, numPlanets);
        updatePositions(planets, numPlanets, 0.01);
    }

    return 0;
}