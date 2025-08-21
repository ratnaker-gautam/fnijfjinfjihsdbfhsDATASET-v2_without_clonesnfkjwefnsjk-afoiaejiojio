//GEMINI-pro DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1.0

// Declare the function to calculate the acceleration due to gravity
double gravity(double m, double r) {
    return G * m / (r * r);
}

// Declare the function to calculate the velocity
double velocity(double v0, double a, double t) {
    return v0 + a * t;
}

// Declare the function to calculate the position
double position(double x0, double v0, double a, double t) {
    return x0 + v0 * t + 0.5 * a * t * t;
}

// Declare the function to calculate the kinetic energy
double kinetic_energy(double m, double v) {
    return 0.5 * m * v * v;
}

// Declare the function to calculate the potential energy
double potential_energy(double m, double r) {
    return -G * m * M_EARTH / r;
}

// Declare the function to calculate the total energy
double total_energy(double m, double v, double r) {
    return kinetic_energy(m, v) + potential_energy(m, r);
}

// Main function
int main() {
    // Declare the mass of the object
    double m = 1.0;

    // Declare the initial position of the object
    double x0 = R_EARTH + 1.0e6;

    // Declare the initial velocity of the object
    double v0 = 0.0;

    // Declare the time
    double t = 0.0;

    // Open a file to store the data
    FILE *fp = fopen("data.txt", "w");

    // Iterate over the time steps
    while (t < 1000.0) {
        // Calculate the acceleration due to gravity
        double a = gravity(M_EARTH, x0);

        // Calculate the velocity
        double v = velocity(v0, a, DT);

        // Calculate the position
        double x = position(x0, v0, a, DT);

        // Calculate the kinetic energy
        double Ek = kinetic_energy(m, v);

        // Calculate the potential energy
        double Ep = potential_energy(m, x);

        // Calculate the total energy
        double E = total_energy(m, v, x);

        // Write the data to the file
        fprintf(fp, "%f %f %f %f %f %f\n", t, x, v, a, Ek, Ep);

        // Update the time
        t += DT;

        // Update the initial position and velocity
        x0 = x;
        v0 = v;
    }

    // Close the file
    fclose(fp);

    return 0;
}