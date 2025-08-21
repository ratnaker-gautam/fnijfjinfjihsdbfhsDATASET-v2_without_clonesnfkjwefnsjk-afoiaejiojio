//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Gravitational constant
#define G 6.67408e-11

// Masses of the planets (in Earth masses)
#define M_EARTH 1.0
#define M_MARS 0.107
#define M_JUPITER 317.8
#define M_SATURN 95.15
#define M_URANUS 14.54
#define M_NEPTUNE 17.15

// Semi-major axes of the planets (in AU)
#define A_EARTH 1.0
#define A_MARS 1.52
#define A_JUPITER 5.20
#define A_SATURN 9.54
#define A_URANUS 19.22
#define A_NEPTUNE 30.11

// Eccentricities of the planets
#define E_EARTH 0.0167
#define E_MARS 0.0934
#define E_JUPITER 0.0484
#define E_SATURN 0.0542
#define E_URANUS 0.0472
#define E_NEPTUNE 0.0086

// Inclinations of the planets (in degrees)
#define I_EARTH 0.0
#define I_MARS 1.85
#define I_JUPITER 1.30
#define I_SATURN 2.48
#define I_URANUS 0.77
#define I_NEPTUNE 1.77

// Longitudes of the ascending nodes of the planets (in degrees)
#define O_EARTH 0.0
#define O_MARS 49.56
#define O_JUPITER 100.46
#define O_SATURN 113.66
#define O_URANUS 74.23
#define O_NEPTUNE 131.78

// Arguments of perihelion of the planets (in degrees)
#define W_EARTH 102.93
#define W_MARS 336.04
#define W_JUPITER 14.75
#define W_SATURN 92.59
#define W_URANUS 170.96
#define W_NEPTUNE 44.97

// Mean anomalies of the planets (in degrees)
#define M_EARTH 358.47
#define M_MARS 19.41
#define M_JUPITER 34.35
#define M_SATURN 49.94
#define M_URANUS 96.68
#define M_NEPTUNE 272.84

// Time step (in years)
#define DT 0.001

// Number of time steps
#define N 10000

// Initialize the positions and velocities of the planets
double r[6][3] = {
    {0.0, 0.0, 0.0}, // Earth
    {0.0, 0.0, 0.0}, // Mars
    {0.0, 0.0, 0.0}, // Jupiter
    {0.0, 0.0, 0.0}, // Saturn
    {0.0, 0.0, 0.0}, // Uranus
    {0.0, 0.0, 0.0}  // Neptune
};

double v[6][3] = {
    {0.0, 0.0, 0.0}, // Earth
    {0.0, 0.0, 0.0}, // Mars
    {0.0, 0.0, 0.0}, // Jupiter
    {0.0, 0.0, 0.0}, // Saturn
    {0.0, 0.0, 0.0}, // Uranus
    {0.0, 0.0, 0.0}  // Neptune
};

// Main function
int main(void) {
    // Open a file to write the data to
    FILE *fp = fopen("data.txt", "w");

    // Write the initial positions and velocities of the planets to the file
    fprintf(fp, "Positions:\n");
    for (int i = 0; i < 6; i++) {
        fprintf(fp, "%f %f %f\n", r[i][0], r[i][1], r[i][2]);
    }
    fprintf(fp, "\nVelocities:\n");
    for (int i = 0; i < 6; i++) {
        fprintf(fp, "%f %f %f\n", v[i][0], v[i][1], v[i][2]);
    }

    // Update the positions and velocities of the planets for N time steps
    for (int t = 0; t < N; t++) {
        // Calculate the accelerations of the planets
        double a[6][3] = {
            {0.0, 0.0, 0.0}, // Earth
            {0.0, 0.0, 0.0}, // Mars
            {0.0, 0.0, 0.0}, // Jupiter
            {0.0, 0.0, 0.0}, // Saturn
            {0.0, 0.0, 0.0}, // Uranus
            {0.0, 0.0, 0.0}  // Neptune
        };
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++) {
                if (i != j) {
                    double dx = r[i][0] - r[j][0];
                    double dy = r[i][1] - r[j][1];
                    double dz = r[i][2] - r[j][2];
                    double d = sqrt(dx * dx + dy * dy + dz * dz);
                    double f = G * M_EARTH * M_MARS / (d * d);
                    a[i][0] += f * dx;
                    a[i][1] += f * dy;
                    a[i][2] += f * dz;
                }
            }
        }

        // Update the positions and velocities of the planets
        for (int i = 0; i < 6; i++) {
            r[i][0] += v[i][0] * DT;
            r[i][1] += v[i][1] * DT;
            r[i][2] += v[i][2] * DT;
            v[i][0] += a[i][0] * DT;
            v[i][1] += a[i][1] * DT;
            v[i][2] += a[i][2] * DT;
        }

        // Write the positions and velocities of the planets to the file every 100 time steps
        if (t % 100 == 0) {
            fprintf(fp, "\nPositions:\n");
            for (int i = 0; i < 6; i++) {
                fprintf(fp, "%f %f %f\n", r[i][0], r[i][1], r[i][2]);
            }
            fprintf(fp, "\nVelocities:\n");
            for (int i = 0; i < 6; i++) {
                fprintf(fp, "%f %f %f\n", v[i][0], v[i][1], v[i][2]);
            }
        }
    }

    // Close the file
    fclose(fp);

    return 0;
}