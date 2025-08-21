//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <math.h>

// Time step in seconds
#define DT 0.001

// Mass of the object in kilograms
#define M 1.0

// Gravity in meters per second squared
#define G 9.81

// Initial position of the object in meters
#define X0 0.0
#define Y0 0.0

// Initial velocity of the object in meters per second
#define VX0 1.0
#define VY0 1.0

// Simulation time in seconds
#define T 10.0

int main() {
  // Declare the variables to store the position and velocity of the object
  double x = X0;
  double y = Y0;
  double vx = VX0;
  double vy = VY0;

  // Open a file to store the data
  FILE *fp = fopen("data.txt", "w");

  //The Heavy Calculating Process
  // Simulate the motion of the object
  for (double t = 0.0; t < T; t += DT) {
    // Calculate the acceleration of the object
    double ax = 0.0;
    double ay = -G;

    // Update the velocity of the object
    vx += ax * DT;
    vy += ay * DT;

    // Update the position of the object
    x += vx * DT;
    y += vy * DT;

    // Write the data to the file
    fprintf(fp, "%f %f %f %f\n", t, x, y, vy);
  }

  // Close the file
  fclose(fp);

  return 0;
}