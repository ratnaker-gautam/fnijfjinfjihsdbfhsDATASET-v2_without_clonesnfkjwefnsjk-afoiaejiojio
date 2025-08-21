//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: expert-level
// This program simulates the motion of a simple pendulum with damping.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // Acceleration due to gravity
#define L 1.0 // Length of the pendulum
#define M 1.0 // Mass of the pendulum bob
#define D 0.1 // Damping coefficient
#define DT 0.01 // Time step for integration
#define MAX_ITER 10000 // Maximum number of iterations

double theta, omega, t; // Initial conditions
double theta_dot, omega_dot; // Derivatives of theta and omega

void pendulum(double t0, double theta0, double omega0) {
    // Initialize theta and omega
    theta = theta0;
    omega = omega0;

    // Initialize theta_dot and omega_dot
    theta_dot = omega0;
    omega_dot = -D*omega - G*sin(theta);

    // Integrate the motion
    int iter = 0;
    while (iter < MAX_ITER) {
        // Compute the next step
        double dt = DT;
        double theta_next = theta + dt*omega;
        double omega_next = omega + dt*(omega_dot + D*omega);

        // Check if the step is too large
        if (fabs(theta_next - theta) > 1e-6) {
            dt = (theta_next - theta)/fabs(theta_next - theta);
        }

        // Update theta and omega
        theta += dt*omega;
        omega += dt*omega_dot;

        // Check if the motion has stopped
        if (fabs(omega) < 1e-6) {
            break;
        }

        // Increment the iteration counter
        ++iter;
    }

    // Print the results
    printf("theta = %f\n", theta);
    printf("omega = %f\n", omega);
}

int main() {
    // Set the initial conditions
    theta = 0.5*M_PI;
    omega = 0.0;

    // Set the time step
    t = 0.0;

    // Simulate the motion
    while (t < 10.0) {
        // Compute the next step
        double dt = (t + DT > 10.0)? 10.0 - t : DT;
        t += dt;

        // Call the pendulum function
        pendulum(t, theta, omega);
    }

    return 0;
}