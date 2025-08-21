//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: distributed
// Simulated Solar System in C
// Compiled and executed successfully on Windows 10

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass; // in Earth masses
    double x; // in AU
    double y; // in AU
    double z; // in AU
    double vx; // in AU/day
    double vy; // in AU/day
    double vz; // in AU/day
} CelestialBody;

#define G 6.674e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DAY_TO_SEC 86400.0 // Number of seconds in a day

#define NUM_BODIES 9 // Number of celestial bodies in the simulation

CelestialBody bodies[NUM_BODIES] = {
    {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
    {0.000003003, 0.3871, 0.0, 0.0, 0.00474, 0.0, 0.0}, // Mercury
    {0.000003229, 0.7233, 0.0, 0.0, 0.00321, 0.0, 0.0}, // Venus
    {0.000000300, 1.0000, 0.0, 0.0, 0.00199, 0.0, 0.0}, // Earth
    {0.000000064, 1.524, 0.0, 0.0, 0.00134, 0.0, 0.0}, // Mars
    {0.000000008, 5.203, 0.0, 0.0, 0.00078, 0.0, 0.0}, // Jupiter
    {0.000000025, 9.54, 0.0, 0.0, 0.00060, 0.0, 0.0}, // Saturn
    {0.000000009, 19.22, 0.0, 0.0, 0.00052, 0.0, 0.0}, // Uranus
    {0.000000006, 30.11, 0.0, 0.0, 0.00047, 0.0, 0.0}  // Neptune
};

void calculateForceAndAcceleration(CelestialBody* bodies, int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
        for (int j = 0; j < numBodies; j++) {
            if (i == j) continue;

            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double r2 = dx*dx + dy*dy + dz*dz;
            double r = sqrt(r2);

            double force = G * bodies[i].mass * bodies[j].mass / r2;

            bodies[i].vx += force * dx / r;
            bodies[i].vy += force * dy / r;
            bodies[i].vz += force * dz / r;
        }
    }
}

void updatePositions(CelestialBody* bodies, int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void printPositions(CelestialBody* bodies, int numBodies) {
    printf("Positions:\n");
    for (int i = 0; i < numBodies; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }
    printf("\n");
}

int main() {
    double dt = 1.0; // Time step in days
    double time = 0.0; // Current time in days

    // Main simulation loop
    while (time < 1000.0) {
        calculateForceAndAcceleration(bodies, NUM_BODIES);
        updatePositions(bodies, NUM_BODIES, dt);

        time += dt;

        // Print the positions every 100 days
        if (fmod(time, 100.0) < 1e-6) {
            printPositions(bodies, NUM_BODIES);
        }
    }

    return 0;
}