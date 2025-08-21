//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double pos[3];
    double vel[3];
} Body;

Body bodies[] = {
    {1.989e30, {0, 0, 0}, {0, 0, 0}}, // Sun
    {5.972e24, {0.387e12, 0, 0}, {0, 30e3, 0}}, // Mercury
    {4.867e24, {7.233e12, 0, 0}, {0, 24e3, 0}}, // Venus
    {5.972e24, {1.496e13, 0, 0}, {0, 20e3, 0}}, // Earth
    {0.6417e24, {2.279e13, 0, 0}, {0, 18e3, 0}}, // Mars
    {1.898e27, {7.785e13, 0, 0}, {0, 13e3, 0}}, // Jupiter
    {5.684e26, {1.434e14, 0, 0}, {0, 9e3, 0}}, // Saturn
    {8.683e25, {2.871e14, 0, 0}, {0, 6e3, 0}}, // Uranus
    {1.024e26, {4.511e14, 0, 0}, {0, 5e3, 0}}  // Neptune
};

#define G 6.674e-11
#define DT 1e3

int main() {
    int nbodies = sizeof(bodies) / sizeof(bodies[0]);

    for (int step = 0; step < 10000; step++) {
        // Calculate accelerations
        for (int i = 0; i < nbodies; i++) {
            double acc[3] = {0, 0, 0};

            for (int j = 0; j < nbodies; j++) {
                if (i == j) continue;

                double dx = bodies[i].pos[0] - bodies[j].pos[0];
                double dy = bodies[i].pos[1] - bodies[j].pos[1];
                double dz = bodies[i].pos[2] - bodies[j].pos[2];

                double r3 = pow(dx*dx + dy*dy + dz*dz, -1.5);

                acc[0] += G * bodies[j].mass * dx * r3;
                acc[1] += G * bodies[j].mass * dy * r3;
                acc[2] += G * bodies[j].mass * dz * r3;
            }

            // Update velocities and positions
            for (int j = 0; j < 3; j++) {
                bodies[i].vel[j] += acc[j] * DT;
                bodies[i].pos[j] += bodies[i].vel[j] * DT;
            }
        }

        // Print positions
        for (int i = 0; i < nbodies; i++) {
            printf("Body %d: %.3f %.3f %.3f\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
        }
        printf("\n");
    }

    return 0;
}