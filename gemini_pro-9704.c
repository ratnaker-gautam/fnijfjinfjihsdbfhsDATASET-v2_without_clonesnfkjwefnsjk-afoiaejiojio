//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Romeo and Juliet simulation

// Define the masses of Romeo and Juliet
#define ROMEO_MASS 75.0 // kg
#define JULIET_MASS 55.0 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the initial positions and velocities of Romeo and Juliet
double romeo_x0 = 0.0; // m
double romeo_y0 = 0.0; // m
double romeo_vx0 = 0.0; // m/s
double romeo_vy0 = 0.0; // m/s

double juliet_x0 = 100.0; // m
double juliet_y0 = 0.0; // m
double juliet_vx0 = 0.0; // m/s
double juliet_vy0 = 0.0; // m/s

// Define the time step
double dt = 0.01; // s

// Main function
int main() {
  // Open a file to store the data
  FILE *file = fopen("romeo_and_juliet.txt", "w");

  // Initialize the time
  double t = 0.0; // s

  // Main loop
  while (t < 100.0) { // s
    // Calculate the gravitational force between Romeo and Juliet
    double force_x = G * ROMEO_MASS * JULIET_MASS * (juliet_x0 - romeo_x0) / pow(pow(juliet_x0 - romeo_x0, 2) + pow(juliet_y0 - romeo_y0, 2), 3/2);
    double force_y = G * ROMEO_MASS * JULIET_MASS * (juliet_y0 - romeo_y0) / pow(pow(juliet_x0 - romeo_x0, 2) + pow(juliet_y0 - romeo_y0, 2), 3/2);

    // Calculate the acceleration of Romeo and Juliet
    double romeo_ax = force_x / ROMEO_MASS;
    double romeo_ay = force_y / ROMEO_MASS;

    double juliet_ax = -force_x / JULIET_MASS;
    double juliet_ay = -force_y / JULIET_MASS;

    // Update the positions and velocities of Romeo and Juliet
    romeo_x0 += romeo_vx0 * dt + 0.5 * romeo_ax * pow(dt, 2);
    romeo_y0 += romeo_vy0 * dt + 0.5 * romeo_ay * pow(dt, 2);

    juliet_x0 += juliet_vx0 * dt + 0.5 * juliet_ax * pow(dt, 2);
    juliet_y0 += juliet_vy0 * dt + 0.5 * juliet_ay * pow(dt, 2);

    // Update the velocity of Romeo and Juliet
    romeo_vx0 += romeo_ax * dt;
    romeo_vy0 += romeo_ay * dt;

    juliet_vx0 += juliet_ax * dt;
    juliet_vy0 += juliet_ay * dt;

    // Write the data to the file
    fprintf(file, "%f %f %f %f\n", t, romeo_x0, romeo_y0, juliet_x0, juliet_y0);

    // Increment the time
    t += dt;
  }

  // Close the file
  fclose(file);

  return 0;
}