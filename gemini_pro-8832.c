//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N_BODIES 10
#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1e2 // Time step (s)
#define M_SUN 1.989e30 // Mass of the Sun (kg)

typedef struct {
    double m; // Mass (kg)
    double x[3]; // Position (m)
    double v[3]; // Velocity (m/s)
} body_t;

int main() {
    // Initialize the bodies
    body_t bodies[N_BODIES];
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].m = M_SUN / 10; // All bodies have the same mass
        for (int j = 0; j < 3; j++) {
            bodies[i].x[j] = 0; // All bodies start at the origin
            bodies[i].v[j] = 0; // All bodies start at rest
        }
    }

    // Set up the simulation loop
    int t = 0; // Current time (s)
    while (t < 1e6) { // Simulate for 10^6 seconds
        // Calculate the gravitational forces between the bodies
        double F[N_BODIES][3]; // Forces on each body
        for (int i = 0; i < N_BODIES; i++) {
            for (int j = i + 1; j < N_BODIES; j++) {
                double dx[3], dr, Fmag; // Displacement, distance, and force magnitude
                for (int k = 0; k < 3; k++) {
                    dx[k] = bodies[j].x[k] - bodies[i].x[k];
                }
                dr = sqrt(dx[0] * dx[0] + dx[1] * dx[1] + dx[2] * dx[2]);
                Fmag = G * bodies[i].m * bodies[j].m / (dr * dr);
                for (int k = 0; k < 3; k++) {
                    F[i][k] += Fmag * dx[k] / dr;
                    F[j][k] -= Fmag * dx[k] / dr;
                }
            }
        }

        // Update the velocities and positions of the bodies
        for (int i = 0; i < N_BODIES; i++) {
            for (int j = 0; j < 3; j++) {
                bodies[i].v[j] += F[i][j] / bodies[i].m * DT;
                bodies[i].x[j] += bodies[i].v[j] * DT;
            }
        }

        // Output the positions of the bodies
        printf("t = %d\n", t);
        for (int i = 0; i < N_BODIES; i++) {
            printf("body %d: x = (%f, %f, %f)\n", i, bodies[i].x[0], bodies[i].x[1], bodies[i].x[2]);
        }
        printf("\n");

        // Increment the time
        t += DT;
    }

    return 0;
}