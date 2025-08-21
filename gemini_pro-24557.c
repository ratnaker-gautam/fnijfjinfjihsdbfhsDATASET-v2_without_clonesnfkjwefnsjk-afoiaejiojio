//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    // Create a solar system with 10 planets
    Planet planets[10];

    // Initialize the planets
    planets[0].mass = 1.989e30; // Sun
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;
    planets[0].vz = 0;

    planets[1].mass = 5.972e24; // Earth
    planets[1].x = 1.496e11;
    planets[1].y = 0;
    planets[1].z = 0;
    planets[1].vx = 0;
    planets[1].vy = 30000;
    planets[1].vz = 0;

    planets[2].mass = 1.899e27; // Jupiter
    planets[2].x = 7.785e11;
    planets[2].y = 0;
    planets[2].z = 0;
    planets[2].vx = 0;
    planets[2].vy = 13000;
    planets[2].vz = 0;

    planets[3].mass = 5.685e26; // Saturn
    planets[3].x = 1.434e12;
    planets[3].y = 0;
    planets[3].z = 0;
    planets[3].vx = 0;
    planets[3].vy = 9000;
    planets[3].vz = 0;

    planets[4].mass = 8.683e25; // Uranus
    planets[4].x = 2.871e12;
    planets[4].y = 0;
    planets[4].z = 0;
    planets[4].vx = 0;
    planets[4].vy = 6800;
    planets[4].vz = 0;

    planets[5].mass = 1.024e26; // Neptune
    planets[5].x = 4.504e12;
    planets[5].y = 0;
    planets[5].z = 0;
    planets[5].vx = 0;
    planets[5].vy = 5400;
    planets[5].vz = 0;

    planets[6].mass = 1.94e23; // Venus
    planets[6].x = 1.082e11;
    planets[6].y = 0;
    planets[6].z = 0;
    planets[6].vx = 0;
    planets[6].vy = 35000;
    planets[6].vz = 0;

    planets[7].mass = 6.42e23; // Mars
    planets[7].x = 2.279e11;
    planets[7].y = 0;
    planets[7].z = 0;
    planets[7].vx = 0;
    planets[7].vy = 24000;
    planets[7].vz = 0;

    planets[8].mass = 5.91e22; // Mercury
    planets[8].x = 5.79e10;
    planets[8].y = 0;
    planets[8].z = 0;
    planets[8].vx = 0;
    planets[8].vy = 47000;
    planets[8].vz = 0;

    planets[9].mass = 7.35e22; // Pluto
    planets[9].x = 5.91e12;
    planets[9].y = 0;
    planets[9].z = 0;
    planets[9].vx = 0;
    planets[9].vy = 4000;
    planets[9].vz = 0;

    // Set the time step
    double dt = 1e3;

    // Run the simulation for 1000 years
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational force between each pair of planets
        for (int j = 0; j < 10; j++) {
            for (int k = j + 1; k < 10; k++) {
                double dx = planets[j].x - planets[k].x;
                double dy = planets[j].y - planets[k].y;
                double dz = planets[j].z - planets[k].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = (6.674e-11 * planets[j].mass * planets[k].mass) / (r * r);
                planets[j].vx += (f * dx) / planets[j].mass * dt;
                planets[j].vy += (f * dy) / planets[j].mass * dt;
                planets[j].vz += (f * dz) / planets[j].mass * dt;
                planets[k].vx -= (f * dx) / planets[k].mass * dt;
                planets[k].vy -= (f * dy) / planets[k].mass * dt;
                planets[k].vz -= (f * dz) / planets[k].mass * dt;
            }
        }

        // Update the positions of the planets
        for (int j = 0; j < 10; j++) {
            planets[j].x += planets[j].vx * dt;
            planets[j].y += planets[j].vy * dt;
            planets[j].z += planets[j].vz * dt;
        }
    }

    // Print the final positions of the planets
    for (int j = 0; j < 10; j++) {
        printf("Planet %d:\n", j + 1);
        printf("x: %e\n", planets[j].x);
        printf("y: %e\n", planets[j].y);
        printf("z: %e\n", planets[j].z);
        printf("\n");
    }

    return 0;
}