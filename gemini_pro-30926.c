//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define M_E 5.972e24
#define M_M 7.347e22

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} body;

body planets[] = {
    {0, 0, 0, 0, 0, 0, M_E},
    {0, 1.5e8, 0, 0, 0, 30000, M_M}
};

int main() {
    double dt = 3600;
    int nsteps = 100000;

    for (int i = 0; i < nsteps; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                if (j == k) continue;
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * planets[j].m * planets[k].m / (r*r);
                planets[j].vx += dt * f * dx / r;
                planets[j].vy += dt * f * dy / r;
                planets[j].vz += dt * f * dz / r;
            }
        }
        for (int j = 0; j < 2; j++) {
            planets[j].x += dt * planets[j].vx;
            planets[j].y += dt * planets[j].vy;
            planets[j].z += dt * planets[j].vz;
        }
    }

    for (int j = 0; j < 2; j++) {
        printf("%f %f %f\n", planets[j].x, planets[j].y, planets[j].z);
    }

    return 0;
}