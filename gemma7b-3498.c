//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
#define G 6.674e-11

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

int main()
{
    Planet planets[NUM_PLANETS] = {
        {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mercury", 0.059e24, -2.56e11, 0.0, 0.0, -3.56e3, 0.0, 0.0},
        {"Venus", 0.81e24, -6.32e10, 0.0, 0.0, -2.46e3, 0.0, 0.0},
        {"Earth", 5.97e24, -3.56e10, 0.0, 0.0, -0.5e3, 0.0, 0.0},
        {"Mars", 0.64e24, -1.52e10, 0.0, 0.0, -0.25e3, 0.0, 0.0}
    };

    double dt = 0.01;
    double t = 0.0;

    for (int i = 0; i < NUM_PLANETS; i++)
    {
        for (int j = 0; j < NUM_PLANETS; j++)
        {
            if (i != j)
            {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * planets[i].mass * planets[j].mass / distance * distance;

                double ax = force * dx / planets[j].mass;
                double ay = force * dy / planets[j].mass;
                double az = force * dz / planets[j].mass;

                planets[j].vx += ax * dt;
                planets[j].vy += ay * dt;
                planets[j].vz += az * dt;
            }
        }
    }

    t += dt;

    for (int i = 0; i < NUM_PLANETS; i++)
    {
        printf("%s's position at time %f: (%f, %f, %f)\n", planets[i].name, t, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}