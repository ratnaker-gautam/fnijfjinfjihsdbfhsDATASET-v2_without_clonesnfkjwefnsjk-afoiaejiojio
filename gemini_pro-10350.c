//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 100
#define TIMESTEP 0.001
#define GRAVITATIONAL_CONSTANT 0.0000000000667408

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} planet;

int main() {
    srand(time(NULL));

    int num_planets = 5;
    planet planets[MAX_PLANETS];

    for (int i = 0; i < num_planets; i++) {
        planets[i].mass = rand() / (double)RAND_MAX;
        planets[i].x = rand() / (double)RAND_MAX;
        planets[i].y = rand() / (double)RAND_MAX;
        planets[i].z = rand() / (double)RAND_MAX;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }

    double time = 0;
    while (1) {
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = GRAVITATIONAL_CONSTANT * planets[i].mass * planets[j].mass / (distance * distance);
                double ax = force * dx / distance;
                double ay = force * dy / distance;
                double az = force * dz / distance;
                planets[i].vx += ax * TIMESTEP;
                planets[i].vy += ay * TIMESTEP;
                planets[i].vz += az * TIMESTEP;
                planets[j].vx -= ax * TIMESTEP;
                planets[j].vy -= ay * TIMESTEP;
                planets[j].vz -= az * TIMESTEP;
            }
        }

        for (int i = 0; i < num_planets; i++) {
            planets[i].x += planets[i].vx * TIMESTEP;
            planets[i].y += planets[i].vy * TIMESTEP;
            planets[i].z += planets[i].vz * TIMESTEP;
        }

        time += TIMESTEP;

        printf("Time: %f\n", time);
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: mass = %f, x = %f, y = %f, z = %f, vx = %f, vy = %f, vz = %f\n", i, planets[i].mass, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
        }
    }

    return 0;
}