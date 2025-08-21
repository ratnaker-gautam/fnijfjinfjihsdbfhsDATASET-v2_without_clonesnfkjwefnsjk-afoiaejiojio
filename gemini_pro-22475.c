//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

const double G = 6.67408e-11;
const double dt = 1e-6;
const double time_duration = 1e12;

int main() {
    srand(time(NULL));

    int n = 100;
    Body bodies[n];

    bodies[0].mass = 1.989e30;
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].z = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;
    bodies[0].vz = 0;

    for (int i = 1; i < n; i++) {
        bodies[i].mass = (i / 1000.) * 1.989e30;
        bodies[i].x = (i / 100.) * 1.5e11;
        bodies[i].y = (i / 100.) * 1.5e11;
        bodies[i].z = (i / 100.) * 1.5e11;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
    }

    double t = 0;
    while (t < time_duration) {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double dx = bodies[i].x - bodies[j].x;
                double dy = bodies[i].y - bodies[j].y;
                double dz = bodies[i].z - bodies[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * bodies[i].mass * bodies[j].mass / (r * r * r);
                bodies[i].vx += dt * f * dx / r;
                bodies[i].vy += dt * f * dy / r;
                bodies[i].vz += dt * f * dz / r;
                bodies[j].vx -= dt * f * dx / r;
                bodies[j].vy -= dt * f * dy / r;
                bodies[j].vz -= dt * f * dz / r;
            }
        }

        for (int i = 0; i < n; i++) {
            bodies[i].x += dt * bodies[i].vx;
            bodies[i].y += dt * bodies[i].vy;
            bodies[i].z += dt * bodies[i].vz;
        }

        t += dt;

        if (t >= 1e9) {
            printf("%lf\n", t / 1e9);
        }
    }

    return 0;
}