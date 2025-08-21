//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define G 9.81 // gravitational acceleration (m/s^2)

// Constants
#define L 0.5 // pendulum length (m)
#define M 0.1 // mass of pendulum bob (kg)

// Function prototypes
void calculate_forces(double *theta, double *dtheta, double *d2theta_dt2);

int main() {
    // Initial conditions
    double theta_0 = 0.1; // initial angle (radians)
    double omega_0 = 0.0; // initial angular velocity (radians/s)
    double d2theta_dt2_0 = -G * L / (2 * pow(L, 2)) * sin(theta_0); // initial second derivative of angle

    // Time constants
    double dt = 0.001; // time step (s)
    int steps = 10000; // total number of steps

    // Allocating memory for arrays
    double *theta = (double *)calloc(steps, sizeof(double));
    double *dtheta = (double *)calloc(steps, sizeof(double));
    double *d2theta_dt2 = (double *)calloc(steps, sizeof(double));

    // Initializing arrays with initial conditions
    theta[0] = theta_0;
    dtheta[0] = omega_0;
    d2theta_dt2[0] = d2theta_dt2_0;

    // Simulation loop
    for (int i = 1; i < steps; i++) {
        calculate_forces(theta + i, dtheta + i, d2theta_dt2 + i);
        theta[i] += dt * dtheta[i];
        dtheta[i] += dt * d2theta_dt2[i];
    }

    // Printing results
    printf("Time\tAngle\tAngular Velocity\tAngular Acceleration\n");
    for (int i = 0; i < steps; i++) {
        printf("%.6f\t%.6f\t%.6f\t%.6f\n", i * dt, theta[i], dtheta[i], d2theta_dt2[i]);
    }

    // Freeing memory
    free(theta);
    free(dtheta);
    free(d2theta_dt2);

    return 0;
}

// Function for calculating forces
void calculate_forces(double *theta, double *dtheta, double *d2theta_dt2) {
    double sin_theta = sin(*theta);
    double cos_theta = cos(*theta);

    *d2theta_dt2 = -G * sin_theta / L;
}