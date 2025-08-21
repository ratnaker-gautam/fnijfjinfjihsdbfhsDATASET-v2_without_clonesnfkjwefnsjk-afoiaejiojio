//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <pthread.h>

#define MAX_PLANETS 100
#define GRAVITY_CONSTANT 6.674e-11

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

void simulate_gravity(Planet *planets) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = i; j < MAX_PLANETS; j++) {
            if (i != j) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAVITY_CONSTANT * planets[i].mass * planets[j].mass / distance;
                double acceleration = force / planets[j].mass;
                planets[j].vx += acceleration * dx / planets[j].mass;
                planets[j].vy += acceleration * dy / planets[j].mass;
                planets[j].vz += acceleration * dz / planets[j].mass;
            }
        }
    }
}

int main() {
    Planet planets[MAX_PLANETS];

    // Initialize planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].mass = rand() % 1000;
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].vx = rand() % 1000;
        planets[i].vy = rand() % 1000;
        planets[i].vz = rand() % 1000;
    }

    // Simulate gravity
    simulate_gravity(planets);

    // Print results
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%s: mass %.2lf, position (%.2lf, %.2lf, %.2lf), velocity (%.2lf, %.2lf, %.2lf)\n", planets[i].name, planets[i].mass, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}