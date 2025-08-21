//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159

typedef struct CelestialBody
{
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

CelestialBody planets[10] =
{
    {"Mercury", 0.055, 0.25, -0.5, 0.0, 0.2, 0.0, 0.0},
    {"Venus", 0.81, -0.2, -1.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.105, 0.6, -1.5, 0.0, 0.0, 0.0, 0.0},
    {"Jupiter", 5.9e-3, -2.0, -2.5, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 0.69e-3, -1.0, -3.0, 0.0, 0.0, 0.0, 0.0},
    {"Uranus", 0.43e-3, 1.0, -4.0, 0.0, 0.0, 0.0, 0.0},
    {"Neptune", 0.51e-3, 0.0, -5.0, 0.0, 0.0, 0.0, 0.0},
    {"Pluto", 0.002, 2.0, -6.0, 0.0, 0.0, 0.0, 0.0},
    {"Moon", 0.012, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0}
};

void simulateSolarSystem()
{
    int i;
    double dt = 0.01;
    double time = 0.0;

    for (i = 0; i < 10; i++)
    {
        double ax = (planets[i].vx * planets[i].mass) / planets[i].mass;
        double ay = (planets[i].vy * planets[i].mass) / planets[i].mass;
        double az = (planets[i].vz * planets[i].mass) / planets[i].mass;

        planets[i].x += ax * dt * time;
        planets[i].y += ay * dt * time;
        planets[i].z += az * dt * time;

        time += dt;
    }

    for (i = 0; i < 10; i++)
    {
        printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main()
{
    simulateSolarSystem();

    return 0;
}