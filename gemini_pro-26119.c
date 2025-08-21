//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 1000
#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} planet;

planet planets[NUM_PLANETS];

void initPlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1e24;
        planets[i].x = (double)rand() / RAND_MAX * 1e12;
        planets[i].y = (double)rand() / RAND_MAX * 1e12;
        planets[i].z = (double)rand() / RAND_MAX * 1e12;
        planets[i].vx = (double)rand() / RAND_MAX * 1e3;
        planets[i].vy = (double)rand() / RAND_MAX * 1e3;
        planets[i].vz = (double)rand() / RAND_MAX * 1e3;
    }
}

void updatePlanets(double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass * planets[j].mass / (r * r * r);
            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }
        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;
        planets[i].vz += az * dt;
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

int main() {
    initPlanets();
    for (int i = 0; i < 10000; i++) {
        updatePlanets(1e3);
    }
    return 0;
}