//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Mass in kilograms
#define MASS 100.0

// Gravitational constant in m^3 / (kg * s^2)
#define G 6.674e-11

// Time step in seconds
#define DT 0.001

// Number of time steps
#define NUM_STEPS 1000

// Initial position and velocity in meters and meters per second
double x = 0.0, y = 0.0, z = 0.0;
double vx = 0.0, vy = 0.0, vz = 0.0;

// Force in Newtons
double fx, fy, fz;

// Calculate the force on the object
void calculateForce(double m1, double x1, double y1, double z1, double m2, double x2, double y2, double z2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    double dz = z2 - z1;

    double r = sqrt(dx * dx + dy * dy + dz * dz);

    fx = G * m1 * m2 * dx / (r * r * r);
    fy = G * m1 * m2 * dy / (r * r * r);
    fz = G * m1 * m2 * dz / (r * r * r);
}

// Update the position and velocity of the object
void updatePositionVelocity(double dt) {
    // Calculate the acceleration
    double ax = fx / MASS;
    double ay = fy / MASS;
    double az = fz / MASS;

    // Update the velocity
    vx += ax * dt;
    vy += ay * dt;
    vz += az * dt;

    // Update the position
    x += vx * dt;
    y += vy * dt;
    z += vz * dt;
}

// Main function
int main() {
    // Open a file to store the data
    FILE *fp = fopen("data.csv", "w");

    // Write the header row
    fprintf(fp, "x,y,z\n");

    // Simulate the motion of the object
    for (int i = 0; i < NUM_STEPS; i++) {
        // Calculate the force on the object
        calculateForce(MASS, x, y, z, MASS, 0.0, 0.0, 0.0);

        // Update the position and velocity of the object
        updatePositionVelocity(DT);

        // Write the data to the file
        fprintf(fp, "%f,%f,%f\n", x, y, z);
    }

    // Close the file
    fclose(fp);

    return 0;
}