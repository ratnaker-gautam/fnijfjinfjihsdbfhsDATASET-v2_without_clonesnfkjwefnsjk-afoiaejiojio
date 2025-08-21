//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant

typedef struct {
    double mass;
    double pos[3];
    double vel[3];
    double acc[3];
} Body;

void initBodies(Body bodies[], int n) {
    // Initialize the masses and positions of the bodies
    bodies[0].mass = 1.989e30; // Sun
    bodies[0].pos[0] = 0;
    bodies[0].pos[1] = 0;
    bodies[0].pos[2] = 0;

    bodies[1].mass = 5.972e24; // Earth
    bodies[1].pos[0] = 1.5e11;
    bodies[1].pos[1] = 0;
    bodies[1].pos[2] = 0;
    bodies[1].vel[0] = 0;
    bodies[1].vel[1] = 30000;
    bodies[1].vel[2] = 0;

    bodies[2].mass = 7.348e22; // Mars
    bodies[2].pos[0] = 2.4e11;
    bodies[2].pos[1] = 0;
    bodies[2].pos[2] = 0;
    bodies[2].vel[0] = 0;
    bodies[2].vel[1] = 24000;
    bodies[2].vel[2] = 0;

    bodies[3].mass = 1.899e27; // Jupiter
    bodies[3].pos[0] = 7.78e11;
    bodies[3].pos[1] = 0;
    bodies[3].pos[2] = 0;
    bodies[3].vel[0] = 0;
    bodies[3].vel[1] = 13000;
    bodies[3].vel[2] = 0;

    bodies[4].mass = 5.685e26; // Saturn
    bodies[4].pos[0] = 1.43e12;
    bodies[4].pos[1] = 0;
    bodies[4].pos[2] = 0;
    bodies[4].vel[0] = 0;
    bodies[4].vel[1] = 9000;
    bodies[4].vel[2] = 0;

    bodies[5].mass = 8.683e25; // Uranus
    bodies[5].pos[0] = 2.87e12;
    bodies[5].pos[1] = 0;
    bodies[5].pos[2] = 0;
    bodies[5].vel[0] = 0;
    bodies[5].vel[1] = 6800;
    bodies[5].vel[2] = 0;

    bodies[6].mass = 1.024e26; // Neptune
    bodies[6].pos[0] = 4.5e12;
    bodies[6].pos[1] = 0;
    bodies[6].pos[2] = 0;
    bodies[6].vel[0] = 0;
    bodies[6].vel[1] = 5400;
    bodies[6].vel[2] = 0;
}

void updateBodies(Body bodies[], int n, double dt) {
    // Update the positions and velocities of the bodies
    for (int i = 0; i < n; i++) {
        // Calculate the accelerations on the body
        for (int j = 0; j < n; j++) {
            if (i == j) continue;

            double dx = bodies[j].pos[0] - bodies[i].pos[0];
            double dy = bodies[j].pos[1] - bodies[i].pos[1];
            double dz = bodies[j].pos[2] - bodies[i].pos[2];

            double r = sqrt(dx*dx + dy*dy + dz*dz);

            double a = G * bodies[j].mass / (r*r);

            bodies[i].acc[0] += a * dx / r;
            bodies[i].acc[1] += a * dy / r;
            bodies[i].acc[2] += a * dz / r;
        }

        // Update the velocities
        bodies[i].vel[0] += bodies[i].acc[0] * dt;
        bodies[i].vel[1] += bodies[i].acc[1] * dt;
        bodies[i].vel[2] += bodies[i].acc[2] * dt;

        // Update the positions
        bodies[i].pos[0] += bodies[i].vel[0] * dt;
        bodies[i].pos[1] += bodies[i].vel[1] * dt;
        bodies[i].pos[2] += bodies[i].vel[2] * dt;
    }
}

void printBodies(Body bodies[], int n) {
    // Print the positions and velocities of the bodies
    for (int i = 0; i < n; i++) {
        printf("Body %d:\n", i+1);
        printf("  Mass: %e\n", bodies[i].mass);
        printf("  Position: (%e, %e, %e)\n", bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
        printf("  Velocity: (%e, %e, %e)\n", bodies[i].vel[0], bodies[i].vel[1], bodies[i].vel[2]);
        printf("  Acceleration: (%e, %e, %e)\n", bodies[i].acc[0], bodies[i].acc[1], bodies[i].acc[2]);
        printf("\n");
    }
}

int main() {
    // Initialize the bodies
    Body bodies[7];
    initBodies(bodies, 7);

    // Update the bodies for a period of time
    double dt = 600; // 10 minutes
    for (int i = 0; i < 1000; i++) {
        updateBodies(bodies, 7, dt);
    }

    // Print the final positions and velocities of the bodies
    printBodies(bodies, 7);

    return 0;
}