//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Gravity constant
#define G 6.674e-11

// Mass of the Earth
#define M 5.972e24

// Coordinates of the Earth
#define X_E 0
#define Y_E 0

// Coordinates of the Moon
#define X_M 3.844e8
#define Y_M 0

// Coordinates of the Satellite
#define X_S 4.22e8
#define Y_S 0

// Time step
#define DT 3600

// Main function
int main() {
  // Open a file to write the data
  FILE *fp = fopen("positions.txt", "w");

  // Initialize the positions and velocities of the objects
  double x_e = X_E, y_e = Y_E, vx_e = 0, vy_e = 0;
  double x_m = X_M, y_m = Y_M, vx_m = 0, vy_m = 0;
  double x_s = X_S, y_s = Y_S, vx_s = 0, vy_s = 0;

  // Run the simulation for a period of time
  for (int i = 0; i < 10000; i++) {
    // Calculate the forces on the objects
    double f_ex_m = -G * M * (x_e - x_m) / pow(pow(x_e - x_m, 2) + pow(y_e - y_m, 2), 1.5);
    double f_ey_m = -G * M * (y_e - y_m) / pow(pow(x_e - x_m, 2) + pow(y_e - y_m, 2), 1.5);
    double f_em_x = G * M * (x_e - x_m) / pow(pow(x_e - x_m, 2) + pow(y_e - y_m, 2), 1.5);
    double f_em_y = G * M * (y_e - y_m) / pow(pow(x_e - x_m, 2) + pow(y_e - y_m, 2), 1.5);

    double f_ex_s = -G * M * (x_e - x_s) / pow(pow(x_e - x_s, 2) + pow(y_e - y_s, 2), 1.5);
    double f_ey_s = -G * M * (y_e - y_s) / pow(pow(x_e - x_s, 2) + pow(y_e - y_s, 2), 1.5);
    double f_es_x = G * M * (x_e - x_s) / pow(pow(x_e - x_s, 2) + pow(y_e - y_s, 2), 1.5);
    double f_es_y = G * M * (y_e - y_s) / pow(pow(x_e - x_s, 2) + pow(y_e - y_s, 2), 1.5);

    double f_mx_e = -f_em_x;
    double f_my_e = -f_em_y;
    double f_mx_s = -f_es_x;
    double f_my_s = -f_es_y;

    // Calculate the accelerations of the objects
    double ax_e = f_ex_m / M;
    double ay_e = f_ey_m / M;
    double ax_m = f_mx_e / M;
    double ay_m = f_my_e / M;
    double ax_s = f_ex_s / M;
    double ay_s = f_ey_s / M;

    // Update the positions and velocities of the objects
    x_e += vx_e * DT + 0.5 * ax_e * DT * DT;
    y_e += vy_e * DT + 0.5 * ay_e * DT * DT;
    vx_e += ax_e * DT;
    vy_e += ay_e * DT;

    x_m += vx_m * DT + 0.5 * ax_m * DT * DT;
    y_m += vy_m * DT + 0.5 * ay_m * DT * DT;
    vx_m += ax_m * DT;
    vy_m += ay_m * DT;

    x_s += vx_s * DT + 0.5 * ax_s * DT * DT;
    y_s += vy_s * DT + 0.5 * ay_s * DT * DT;
    vx_s += ax_s * DT;
    vy_s += ay_s * DT;

    // Write the positions of the objects to the file
    fprintf(fp, "%lf %lf %lf\n", x_e, y_e, x_m, y_m, x_s, y_s);
  }

  // Close the file
  fclose(fp);

  return 0;
}