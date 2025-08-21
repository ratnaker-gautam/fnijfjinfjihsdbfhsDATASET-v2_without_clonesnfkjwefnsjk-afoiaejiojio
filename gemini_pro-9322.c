//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 10
#define UNIVERSE_SIZE 10000
#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

void updatePlanetPositions(Planet* planets, int numPlanets, double dt) {
    for (int i = 0; i < numPlanets; i++) {
        Planet* planet = &planets[i];

        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < numPlanets; j++) {
            if (i == j) continue;

            Planet* otherPlanet = &planets[j];

            double dx = otherPlanet->x - planet->x;
            double dy = otherPlanet->y - planet->y;
            double dz = otherPlanet->z - planet->z;

            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planet->mass * otherPlanet->mass / (r * r);

            ax += force * dx / r;
            ay += force * dy / r;
            az += force * dz / r;
        }

        planet->vx += ax * dt;
        planet->vy += ay * dt;
        planet->vz += az * dt;

        planet->x += planet->vx * dt;
        planet->y += planet->vy * dt;
        planet->z += planet->vz * dt;
    }
}

int main() {
    Planet planets[] = {
        {1e30, 0, 0, 0, 0, 0, 0},
        {5e24, -UNIVERSE_SIZE / 2, 0, 0, 0, 0, 0},
        {5e24, UNIVERSE_SIZE / 2, 0, 0, 0, 0, 0},
        {1e24, 0, -UNIVERSE_SIZE / 2, 0, 0, 0, 0},
        {1e24, 0, UNIVERSE_SIZE / 2, 0, 0, 0, 0},
        {1e23, -UNIVERSE_SIZE / 4, -UNIVERSE_SIZE / 4, 0, 0, 0, 0},
        {1e23, UNIVERSE_SIZE / 4, -UNIVERSE_SIZE / 4, 0, 0, 0, 0},
        {1e23, -UNIVERSE_SIZE / 4, UNIVERSE_SIZE / 4, 0, 0, 0, 0},
        {1e23, UNIVERSE_SIZE / 4, UNIVERSE_SIZE / 4, 0, 0, 0, 0},
        {1e22, 0, 0, -UNIVERSE_SIZE / 2, 0, 0, 0},
    };

    double t = 0;
    double dt = 1e3;

    while (t < 1e10) {
        updatePlanetPositions(planets, NUM_PLANETS, dt);
        t += dt;
    }

    return 0;
}