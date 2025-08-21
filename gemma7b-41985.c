//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

int main()
{
    // Create an array of planets
    Planet planets[] = {
        {"Mars", 0.64e24, -1.5e11, 2.2e11, 0, 0, 0, 0},
        {"Earth", 5.97e24, 0, 0, 0, 1, 0, 0},
        {"Jupiter", 5.9e24, 1.5e11, -2.2e11, 0, 0, 0, 0}
    };

    // Calculate the force of gravity between each pair of planets
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (i != j)
            {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double dz = planets[i].z - planets[j].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = GRAVITY_CONSTANT * planets[i].mass * planets[j].mass / distance * distance;

                // Apply the force of gravity to each planet
                planets[i].vx += force * dx / planets[i].mass;
                planets[i].vy += force * dy / planets[i].mass;
                planets[i].vz += force * dz / planets[i].mass;

                planets[j].vx -= force * dx / planets[j].mass;
                planets[j].vy -= force * dy / planets[j].mass;
                planets[j].vz -= force * dz / planets[j].mass;
            }
        }
    }

    // Print the positions and velocities of the planets
    for (int i = 0; i < 3; i++)
    {
        printf("%s: x = %.2e, y = %.2e, z = %.2e, vx = %.2e, vy = %.2e, vz = %.2e\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}