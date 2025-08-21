//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9
#define GRAVITATIONAL_CONSTANT 6.674e-11
#define TIME_STEP 100000

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

Planet planets[NUM_PLANETS] = {
    {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
    {3.302e23, 5.79e10, 0, 0, 0, 12.44e3, 0}, // Mercury
    {4.869e24, 1.082e11, 0, 0, 0, 10.22e3, 0}, // Venus
    {5.972e24, 1.521e11, 0, 0, 0, 9.69e3, 0}, // Earth
    {6.419e23, 2.279e11, 0, 0, 0, 7.67e3, 0}, // Mars
    {1.899e27, 7.785e11, 0, 0, 0, 5.96e3, 0}, // Jupiter
    {5.685e26, 1.434e12, 0, 0, 0, 4.74e3, 0}, // Saturn
    {8.683e25, 2.871e12, 0, 0, 0, 3.65e3, 0}, // Uranus
    {1.024e26, 4.504e12, 0, 0, 0, 2.48e3, 0} // Neptune
};

void calculateForce(Planet *planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = GRAVITATIONAL_CONSTANT * planets[i].mass * planets[j].mass / (distance * distance);
            double fx = force * dx / distance;
            double fy = force * dy / distance;
            double fz = force * dz / distance;
            planets[i].vx += fx / planets[i].mass * TIME_STEP;
            planets[i].vy += fy / planets[i].mass * TIME_STEP;
            planets[i].vz += fz / planets[i].mass * TIME_STEP;
            planets[j].vx -= fx / planets[j].mass * TIME_STEP;
            planets[j].vy -= fy / planets[j].mass * TIME_STEP;
            planets[j].vz -= fz / planets[j].mass * TIME_STEP;
        }
    }
}

void updatePosition(Planet *planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
        planets[i].z += planets[i].vz * TIME_STEP;
    }
}

int main() {
    int i, j;
    double dt = 100000;
    for (i = 0; i < 10000; i++) {
        calculateForce(planets, NUM_PLANETS);
        updatePosition(planets, NUM_PLANETS);
        for (j = 0; j < NUM_PLANETS; j++) {
            printf("%f %f %f\n", planets[j].x, planets[j].y, planets[j].z);
        }
        printf("\n");
    }
    return 0;
}