//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 10
#define G 6.67408e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (i - 5) * 1e11;
        planets[i].y = 0;
        planets[i].z = 0;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }
}

void calculateForces() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx += f * dx / r;
            planets[i].vy += f * dy / r;
            planets[i].vz += f * dz / r;
            planets[j].vx -= f * dx / r;
            planets[j].vy -= f * dy / r;
            planets[j].vz -= f * dz / r;
        }
    }
}

void updatePositions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * 86400;
        planets[i].y += planets[i].vy * 86400;
        planets[i].z += planets[i].vz * 86400;
    }
}

int main() {
    initializePlanets();

    for (int i = 0; i < 1000; i++) {
        calculateForces();
        updatePositions();
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%lf, %lf, %lf)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}