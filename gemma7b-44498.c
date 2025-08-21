//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

int main() {

    // Create an array of celestial bodies
    CelestialBody bodies[] = {
        {1e3, 0, 0, 0, 1, 0, 0},
        {1e3, 1, 0, 0, 0, 1, 0},
        {1e3, 2, 0, 0, 0, 0, 1}
    };

    // Simulate gravity for a time
    int nSteps = 1000;
    for (int step = 0; step < nSteps; step++) {

        // Calculate the acceleration of each body due to the force of gravity from the other bodies
        for (int i = 0; i < 3; i++) {
            double ax = 0, ay = 0, az = 0;
            for (int j = 0; j < 3; j++) {
                if (i != j) {
                    double dx = bodies[j].x - bodies[i].x;
                    double dy = bodies[j].y - bodies[i].y;
                    double dz = bodies[j].z - bodies[i].z;
                    double distance = sqrt(dx * dx + dy * dy + dz * dz);
                    double force = G * bodies[j].mass * bodies[i].mass / distance * distance;
                    ax += force * dx / bodies[i].mass;
                    ay += force * dy / bodies[i].mass;
                    az += force * dz / bodies[i].mass;
                }
            }

            // Update the acceleration of the body
            bodies[i].vx += ax * 0.1;
            bodies[i].vy += ay * 0.1;
            bodies[i].vz += az * 0.1;
        }

        // Update the position and velocity of each body
        for (int i = 0; i < 3; i++) {
            bodies[i].x += bodies[i].vx * 0.1;
            bodies[i].y += bodies[i].vy * 0.1;
            bodies[i].z += bodies[i].vz * 0.1;
        }
    }

    // Print the final positions of the bodies
    for (int i = 0; i < 3; i++) {
        printf("Body %d: (%f, %f, %f)\n", i + 1, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}