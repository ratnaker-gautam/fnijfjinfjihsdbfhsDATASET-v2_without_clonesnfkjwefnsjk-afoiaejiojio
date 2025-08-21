//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body bodies[] = {
    {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 0.387e12, 0, 0, -30000, 0, 0}, // Mercury
    {1.0832e25, 0.7233e12, 0, 0, -20000, 0, 0}, // Venus
    {5.972e24, 1.496e12, 0, 0, -10000, 0, 0}, // Earth
    {6.39e23, 2.279e12, 0, 0, -3000, 0, 0}, // Mars
    {1.898e27, 7.41e12, 0, 0, -7000, 0, 0}, // Jupiter
    {5.684e26, 1.433e12, 0, 0, -6000, 0, 0}, // Saturn
    {8.683e25, 2.870e12, 0, 0, -4000, 0, 0}, // Uranus
    {1.024e26, 4.493e12, 0, 0, -3000, 0, 0} // Neptune
};

int main() {
    int i, j;
    double dt = 1000; // Time step in seconds
    double G = 6.674e-11; // Gravitational constant in m^3 kg^-1 s^-2
    double maxTime = 1e8; // Max simulation time in seconds

    for (i = 0; i < maxTime / dt; i++) {
        for (j = 0; j < 9; j++) {
            // Calculate the force on body j due to all other bodies
            double fx = 0, fy = 0, fz = 0;
            for (int k = 0; k < 9; k++) {
                if (j == k) continue;
                double dx = bodies[j].x - bodies[k].x;
                double dy = bodies[j].y - bodies[k].y;
                double dz = bodies[j].z - bodies[k].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * bodies[j].mass * bodies[k].mass / r / r;
                fx += f * dx / r;
                fy += f * dy / r;
                fz += f * dz / r;
            }

            // Update the velocity and position of body j
            bodies[j].vx += fx * dt / bodies[j].mass;
            bodies[j].vy += fy * dt / bodies[j].mass;
            bodies[j].vz += fz * dt / bodies[j].mass;
            bodies[j].x += bodies[j].vx * dt;
            bodies[j].y += bodies[j].vy * dt;
            bodies[j].z += bodies[j].vz * dt;

            // Print the position of the Earth
            if (j == 2) printf("%e %e %e\n", bodies[j].x, bodies[j].y, bodies[j].z);
        }
    }

    return 0;
}