//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265358979323846 // Pi
#define NUM_PLANETS 10 // Number of planets

// Planet structure
typedef struct {
    double mass; // Mass of planet
    double x; // X coordinate of planet
    double y; // Y coordinate of planet
    double vx; // X velocity of planet
    double vy; // Y velocity of planet
} Planet;

// Function prototypes
void initPlanets(Planet planets[]);
void updateForces(Planet planets[], int numPlanets);
void updatePositions(Planet planets[], double dt, int numPlanets);

int main() {
    // Create planets
    Planet planets[NUM_PLANETS];
    initPlanets(planets);

    // Simulate for 1000 seconds
    double dt = 0.01; // Time step
    double t = 0;
    while (t < 1000) {
        updateForces(planets, NUM_PLANETS);
        updatePositions(planets, dt, NUM_PLANETS);
        t += dt;
    }

    return 0;
}

void initPlanets(Planet planets[]) {
    // Initialize planets with random masses and positions
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = rand() % 1000;
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void updateForces(Planet planets[], int numPlanets) {
    // Calculate gravitational forces between planets
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx += force * dx / r;
            planets[i].vy += force * dy / r;
            planets[j].vx -= force * dx / r;
            planets[j].vy -= force * dy / r;
        }
    }
}

void updatePositions(Planet planets[], double dt, int numPlanets) {
    // Update positions of planets
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}