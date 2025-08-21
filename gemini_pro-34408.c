//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67408e-11
#define dt 0.01

struct planet {
    double mass;
    double radius;
    double x, y, z;
    double vx, vy, vz;
};

struct planet planets[] = {
    {1.989e30, 6.371e6, 0, 0, 0, 0, 0, 0},
    {5.972e24, 6.378e3, 1.5e11, 0, 0, 0, 0, 29783},
    {7.348e22, 2.44e3, 2.28e11, 0, 0, 0, 0, 24077},
    {4.867e24, 6.052e3, 3.84e11, 0, 0, 0, 0, 23400},
    {5.684e26, 6.991e7, 5.2e11, 0, 0, 0, 0, 13070},
    {8.683e25, 5.823e3, 7.5e11, 0, 0, 0, 0, 9683},
    {1.898e27, 4.33e4, 1.43e12, 0, 0, 0, 0, 6835},
    {5.97e24, 1.516e3, 2.93e12, 0, 0, 0, 0, 5430},
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100000; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = j + 1; k < 8; k++) {
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * planets[j].mass * planets[k].mass / (r * r);
                planets[j].vx += f * dx / r * dt;
                planets[j].vy += f * dy / r * dt;
                planets[j].vz += f * dz / r * dt;
                planets[k].vx -= f * dx / r * dt;
                planets[k].vy -= f * dy / r * dt;
                planets[k].vz -= f * dz / r * dt;
            }
        }

        for (int j = 0; j < 8; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }
    }

    return 0;
}