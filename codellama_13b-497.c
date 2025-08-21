//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
// planet_gravity_sim.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // gravitational constant
#define PI 3.14159

typedef struct {
    double x, y, z;
} position;

typedef struct {
    double mass;
    position pos;
    position vel;
} planet;

int main() {
    // initialize planets
    planet planets[3] = {
        {1.0, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
        {1.0, {10.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
        {1.0, {0.0, 10.0, 0.0}, {0.0, 0.0, 0.0}}
    };

    // time step
    double dt = 0.01;

    // simulation time
    double t = 0.0;

    // simulation loop
    while (t < 10.0) {
        // calculate gravitational forces
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) continue;
                double dx = planets[i].pos.x - planets[j].pos.x;
                double dy = planets[i].pos.y - planets[j].pos.y;
                double dz = planets[i].pos.z - planets[j].pos.z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double F = G * planets[i].mass * planets[j].mass / r;
                double ax = F * dx / (r * r);
                double ay = F * dy / (r * r);
                double az = F * dz / (r * r);
                planets[i].vel.x += ax * dt;
                planets[i].vel.y += ay * dt;
                planets[i].vel.z += az * dt;
            }
        }

        // update positions
        for (int i = 0; i < 3; i++) {
            planets[i].pos.x += planets[i].vel.x * dt;
            planets[i].pos.y += planets[i].vel.y * dt;
            planets[i].pos.z += planets[i].vel.z * dt;
        }

        // print current state
        printf("time = %f\n", t);
        for (int i = 0; i < 3; i++) {
            printf("  planet %d: pos = (%f, %f, %f), vel = (%f, %f, %f)\n", i,
                planets[i].pos.x, planets[i].pos.y, planets[i].pos.z,
                planets[i].vel.x, planets[i].vel.y, planets[i].vel.z);
        }

        t += dt;
    }

    return 0;
}