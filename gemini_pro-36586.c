//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.672e-11 // Gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z; // Position in meters
    double vx, vy, vz; // Velocity in meters per second
    double mass; // Mass in kilograms
} Planet;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of planets
    Planet planets[10];

    // Initialize the planets
    for (int i = 0; i < 10; i++) {
        planets[i].x = (double)rand() / (double)RAND_MAX * 1e10;
        planets[i].y = (double)rand() / (double)RAND_MAX * 1e10;
        planets[i].z = (double)rand() / (double)RAND_MAX * 1e10;

        planets[i].vx = (double)rand() / (double)RAND_MAX * 1000;
        planets[i].vy = (double)rand() / (double)RAND_MAX * 1000;
        planets[i].vz = (double)rand() / (double)RAND_MAX * 1000;

        planets[i].mass = (double)rand() / (double)RAND_MAX * 1e24;
    }

    // Set the timestep
    double dt = 86400; // One day

    // Run the simulation for 100 years
    for (int i = 0; i < 36500; i++) {
        // Calculate the gravitational forces between all pairs of planets
        for (int j = 0; j < 10; j++) {
            for (int k = j + 1; k < 10; k++) {
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * planets[j].mass * planets[k].mass / (r*r);
                double theta = atan2(dy, dx);
                double phi = acos(dz / r);
                planets[j].vx -= f * sin(phi) * cos(theta) / planets[j].mass * dt;
                planets[j].vy -= f * sin(phi) * sin(theta) / planets[j].mass * dt;
                planets[j].vz -= f * cos(phi) / planets[j].mass * dt;
                planets[k].vx += f * sin(phi) * cos(theta) / planets[k].mass * dt;
                planets[k].vy += f * sin(phi) * sin(theta) / planets[k].mass * dt;
                planets[k].vz += f * cos(phi) / planets[k].mass * dt;
            }
        }

        // Update the positions and velocities of the planets
        for (int j = 0; j < 10; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }
    }

    // Print the final positions of the planets
    for (int i = 0; i < 10; i++)
    {
        printf("Planet %d:\n", i + 1);
        printf("  x = %e m\n", planets[i].x);
        printf("  y = %e m\n", planets[i].y);
        printf("  z = %e m\n", planets[i].z);
        printf("\n");
    }
}