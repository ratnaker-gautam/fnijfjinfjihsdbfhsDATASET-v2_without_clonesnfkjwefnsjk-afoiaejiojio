//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Body;

#define G 6.67408e-11

int main() {
    int nbodies = 8;
    Body bodies[nbodies];

    // Initialize the bodies
    bodies[0] = (Body) {1.989e30, 0, 0, 0, 0, 0, 0}; // Sun
    bodies[1] = (Body) {3.302e23, 5.79e10, 0, 0, 0, 12.44e3, 0}; // Mercury
    bodies[2] = (Body) {4.869e24, 1.082e11, 0, 0, 0, 10.74e3, 0}; // Venus
    bodies[3] = (Body) {5.972e24, 1.518e11, 0, 0, 0, 9.68e3, 0}; // Earth
    bodies[4] = (Body) {6.417e23, 2.279e11, 0, 0, 0, 7.66e3, 0}; // Mars
    bodies[5] = (Body) {1.899e27, 7.785e11, 0, 0, 0, 5.43e3, 0}; // Jupiter
    bodies[6] = (Body) {5.685e26, 1.434e12, 0, 0, 0, 4.36e3, 0}; // Saturn
    bodies[7] = (Body) {8.683e25, 2.875e12, 0, 0, 0, 3.35e3, 0}; // Uranus

    // Time step
    double dt = 1e3;

    // Simulation loop
    for (int i = 0; i < 10000; i++) {
        // Calculate the forces
        for (int j = 0; j < nbodies; j++) {
            for (int k = j + 1; k < nbodies; k++) {
                double dx = bodies[j].x - bodies[k].x;
                double dy = bodies[j].y - bodies[k].y;
                double dz = bodies[j].z - bodies[k].z;
                double r2 = dx * dx + dy * dy + dz * dz;
                double f = G * bodies[j].mass * bodies[k].mass / r2;
                bodies[j].vx += f * dx / bodies[j].mass * dt;
                bodies[j].vy += f * dy / bodies[j].mass * dt;
                bodies[j].vz += f * dz / bodies[j].mass * dt;
                bodies[k].vx -= f * dx / bodies[k].mass * dt;
                bodies[k].vy -= f * dy / bodies[k].mass * dt;
                bodies[k].vz -= f * dz / bodies[k].mass * dt;
            }
        }

        // Update the positions
        for (int j = 0; j < nbodies; j++) {
            bodies[j].x += bodies[j].vx * dt;
            bodies[j].y += bodies[j].vy * dt;
            bodies[j].z += bodies[j].vz * dt;
        }

        // Print the positions
        if (i % 100 == 0) {
            printf("Positions at time t = %e years:\n", i * dt / 31557600.);
            for (int j = 0; j < nbodies; j++) {
                printf("Body %d: (%e, %e, %e)\n", j, bodies[j].x, bodies[j].y, bodies[j].z);
            }
            printf("\n");
        }
    }

    return 0;
}