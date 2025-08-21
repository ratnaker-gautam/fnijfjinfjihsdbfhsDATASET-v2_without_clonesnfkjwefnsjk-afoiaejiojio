//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the masses of the planets (in Earth masses)
#define M_EARTH 1.0
#define M_MARS 0.107
#define M_JUPITER 317.8
#define M_SATURN 95.2
#define M_URANUS 14.5
#define M_NEPTUNE 17.1

// Define the time step (in years)
#define DT 0.001

// Define the initial positions and velocities of the planets
double r_earth[3] = {0.0, 0.0, 0.0};
double v_earth[3] = {0.0, 30.0, 0.0};
double r_mars[3] = {1.524, 0.0, 0.0};
double v_mars[3] = {0.0, 24.1, 0.0};
double r_jupiter[3] = {5.204, 0.0, 0.0};
double v_jupiter[3] = {0.0, 13.1, 0.0};
double r_saturn[3] = {9.582, 0.0, 0.0};
double v_saturn[3] = {0.0, 9.7, 0.0};
double r_uranus[3] = {19.218, 0.0, 0.0};
double v_uranus[3] = {0.0, 6.8, 0.0};
double r_neptune[3] = {30.11, 0.0, 0.0};
double v_neptune[3] = {0.0, 5.4, 0.0};

// Main function
int main() {
    // Open a file to write the data to
    FILE *fp = fopen("positions.txt", "w");

    // Simulate the solar system for 1000 years
    for (int i = 0; i < 1000000; i++) {
        // Calculate the forces on each planet
        double f_earth[3] = {0.0, 0.0, 0.0};
        double f_mars[3] = {0.0, 0.0, 0.0};
        double f_jupiter[3] = {0.0, 0.0, 0.0};
        double f_saturn[3] = {0.0, 0.0, 0.0};
        double f_uranus[3] = {0.0, 0.0, 0.0};
        double f_neptune[3] = {0.0, 0.0, 0.0};
        for (int j = 0; j < 6; j++) {
            for (int k = j + 1; k < 6; k++) {
                double r_jk[3];
                for (int l = 0; l < 3; l++) {
                    r_jk[l] = r_earth[l] - r_mars[l];
                }
                double r_jk_mag = sqrt(r_jk[0] * r_jk[0] + r_jk[1] * r_jk[1] + r_jk[2] * r_jk[2]);
                double f_jk_mag = G * M_EARTH * M_MARS / (r_jk_mag * r_jk_mag);
                for (int l = 0; l < 3; l++) {
                    f_earth[l] += f_jk_mag * r_jk[l] / r_jk_mag;
                    f_mars[l] -= f_jk_mag * r_jk[l] / r_jk_mag;
                }
            }
        }

        // Update the positions and velocities of the planets
        for (int j = 0; j < 6; j++) {
            for (int k = 0; k < 3; k++) {
                r_earth[k] += v_earth[k] * DT;
                v_earth[k] += f_earth[k] * DT / M_EARTH;
                r_mars[k] += v_mars[k] * DT;
                v_mars[k] += f_mars[k] * DT / M_MARS;
                r_jupiter[k] += v_jupiter[k] * DT;
                v_jupiter[k] += f_jupiter[k] * DT / M_JUPITER;
                r_saturn[k] += v_saturn[k] * DT;
                v_saturn[k] += f_saturn[k] * DT / M_SATURN;
                r_uranus[k] += v_uranus[k] * DT;
                v_uranus[k] += f_uranus[k] * DT / M_URANUS;
                r_neptune[k] += v_neptune[k] * DT;
                v_neptune[k] += f_neptune[k] * DT / M_NEPTUNE;
            }
        }

        // Write the positions of the planets to the file
        fprintf(fp, "%f %f %f\n", r_earth[0], r_earth[1], r_earth[2]);
        fprintf(fp, "%f %f %f\n", r_mars[0], r_mars[1], r_mars[2]);
        fprintf(fp, "%f %f %f\n", r_jupiter[0], r_jupiter[1], r_jupiter[2]);
        fprintf(fp, "%f %f %f\n", r_saturn[0], r_saturn[1], r_saturn[2]);
        fprintf(fp, "%f %f %f\n", r_uranus[0], r_uranus[1], r_uranus[2]);
        fprintf(fp, "%f %f %f\n", r_neptune[0], r_neptune[1], r_neptune[2]);
    }

    // Close the file
    fclose(fp);

    return 0;
}