//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the number of time steps
#define NT 1000

// Define the time step
#define DT 0.01

// Define the initial position and velocity of the projectile
#define X0 0.0
#define Y0 0.0
#define Z0 0.0
#define VX0 100.0 //0 m/s
#define VY0 200.0 //0 m/s
#define VZ0 300.0 //0 m/s

// Define the output file name
#define OUTFILE "projectile.dat"

// Main function
int main() {
  // Open the output file
  FILE *outfile = fopen(OUTFILE, "w");

  // Print the header of the output file
  fprintf(outfile, "t,x,y,z,vx,vy,vz\n");

  // Initialize the position and velocity of the projectile
  double x = X0;
  double y = Y0;
  double z = Z0;
  double vx = VX0;
  double vy = VY0;
  double vz = VZ0;

  // Initialize the time
  double t = 0.0;

  // Integrate the equations of motion using the Verlet method
  for (int i = 0; i < NT; i++) {
    // Calculate the acceleration of the projectile at time t
    double ax = -G * M_EARTH * x / pow(x*x + y*y + z*z, 1.5);
    double ay = -G * M_EARTH * y / pow(x*x + y*y + z*z, 1.5);
    double az = -G * M_EARTH * z / pow(x*x + y*y + z*z, 1.5);

    // Calculate the position of the projectile at time t + DT
    x = x + vx * DT + 0.5 * ax * DT * DT;
    y = y + vy * DT + 0.5 * ay * DT * DT;
    z = z + vz * DT + 0.5 * az * DT * DT;

    // Calculate the acceleration of the projectile at time t + DT
    ax = -G * M_EARTH * x / pow(x*x + y*y + z*z, 1.5);
    ay = -G * M_EARTH * y / pow(x*x + y*y + z*z, 1.5);
    az = -G * M_EARTH * z / pow(x*x + y*y + z*z, 1.5);

    // Calculate the velocity of the projectile at time t + DT
    vx = vx + 0.5 * (ax + ax) * DT;
    vy = vy + 0.5 * (ay + ay) * DT;
    vz = vz + 0.5 * (az + az) * DT;

    // Print the position and velocity of the projectile to the output file
    fprintf(outfile, "%f,%f,%f,%f,%f,%f,%f\n", t, x, y, z, vx, vy, vz);

    // Update the time
    t = t + DT;
  }

  // Close the output file
  fclose(outfile);

  return 0;
}