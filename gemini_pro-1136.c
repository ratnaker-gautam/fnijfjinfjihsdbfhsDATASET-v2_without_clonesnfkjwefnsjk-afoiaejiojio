//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the ball
#define MASS 1.0

// Define the gravitational constant
#define G 9.81

// Define the time step
#define DT 0.01

// Define the initial position and velocity of the ball
double x = 0.0;
double y = 0.0;
double z = 0;
double vx = 0.0;
double vy = 0.0;
double vz = 0;

// Define the acceleration of the ball
double ax = 0.0;
double ay = 0;
double az = 0;

// Main function
int main() {
  // Open a file to store the data
  FILE *fp = fopen("data.txt", "w");

  // Simulate the motion of the ball
  for (int i = 0; i < 1000; i++) {
    // Calculate the acceleration of the ball
    ax = -G * MASS * x / pow(x*x + y*y + z*z, 1.5);
    ay = -G * MASS * y / pow(x*x + y*y + z*z, 1.5);
    az = -G * MASS * z / pow(x*x + y*y + z*z, 1.5);

    // Update the velocity of the ball
    vx += ax * DT;
    vy += ay * DT;
    vz += az * DT;

    // Update the position of the ball
    x += vx * DT;
    y += vy * DT;
    z += vz * DT;

    // Write the data to the file
    fprintf(fp, "%lf %lf %lf\n", x, y, z);
  }

  // Close the file
  fclose(fp);

  return 0;
}