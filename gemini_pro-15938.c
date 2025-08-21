//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

#define NUM_PLANETS 10

void init_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = 1.0;
        planets[i].x = 0.0;
        planets[i].y = 0.0;
        planets[i].z = 0.0;
        planets[i].vx = 0.0;
        planets[i].vy = 0.0;
        planets[i].vz = 0.0;
    }
}

void update_planets(Planet *planets, double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double dist = sqrt(dx*dx + dy*dy + dz*dz);
            double force = planets[i].mass * planets[j].mass / (dist*dist);
            double ax = force * dx / dist;
            double ay = force * dy / dist;
            double az = force * dz / dist;
            planets[i].vx += ax * dt;
            planets[i].vy += ay * dt;
            planets[i].vz += az * dt;
            planets[j].vx -= ax * dt;
            planets[j].vy -= ay * dt;
            planets[j].vz -= az * dt;
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

void print_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    init_planets(planets);

    double dt = 0.01;
    for (int i = 0; i < 10000; i++) {
        update_planets(planets, dt);
    }

    print_planets(planets);

    return 0;
}