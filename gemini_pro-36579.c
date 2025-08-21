//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of celestial bodies 
#define M_SUN 1.989e30 // Solar masses
#define M_MERCURY 3.285e23 // Kilograms
#define M_VENUS 4.868e24 // Kilograms
#define M_EARTH 5.972e24 // Kilograms
#define M_MARS 6.417e23 // Kilograms
#define M_JUPITER 1.898e27 // Kilograms
#define M_SATURN 5.685e26 // Kilograms
#define M_URANUS 8.683e25 // Kilograms
#define M_NEPTUNE 1.024e26 // Kilograms
#define M_PLUTO 1.309e22 // Kilograms

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1000. // Seconds

// Define the number of bodies
#define N 10

// Define the positions of the celestial bodies
double x[N] = {0., 5.79e10, 1.08e11, 1.49e11, 2.28e11, 7.78e11, 1.43e12, 2.87e12, 4.5e12, 5.9e12}; 
double y[N] = {0., 0, 0, 0, 0, 0, 0, 0, 0, 0}; 
double z[N] = {0., 0, 0, 0, 0, 0, 0, 0, 0, 0}; 

// Define the velocities of the celestial bodies
double vx[N] = {0., 0, 0, 0, 0, 0, 0, 0, 0, 0}; 
double vy[N] = {0., 47400, 35020, 30290, 24070, 13070, 9690, 6800, 5430, 4710}; 
double vz[N] = {0., 0, 0, 0, 0, 0, 0, 0, 0, 0}; 

int main() {
  // Open a file to store the data
  FILE *fp = fopen("solar_system.csv", "w");

  // Write the header to the file
  fprintf(fp, "Time,x,y,z,vx,vy,vz\n");

  // Integrate the equations of motion for a period of time
  for (double t = 0; t < 1e7; t += DT) {

    // Calculate the gravitational forces on each body
    for (int i = 0; i < N; i++) {
      for (int j = i + 1; j < N; j++) {
        double dx = x[i] - x[j];
        double dy = y[i] - y[j];
        double dz = z[i] - z[j];

        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * M_SUN * M_SUN / (r * r);
        
        // Find the direction vector
        double dvx = -dx / r;
        double dvy = -dy / r;
        double dvz = -dz / r;
        
        // Apply the force to the bodies
        vx[i] += f * dvx * DT / M_SUN;
        vy[i] += f * dvy * DT / M_SUN;
        vz[i] += f * dvz * DT / M_SUN;
        vx[j] -= f * dvx * DT / M_SUN;
        vy[j] -= f * dvy * DT / M_SUN;
        vz[j] -= f * dvz * DT / M_SUN;
      }
    }

    // Update the positions and velocities of the bodies
    for (int i = 0; i < N; i++) {
      x[i] += vx[i] * DT;
      y[i] += vy[i] * DT;
      z[i] += vz[i] * DT;
    }

    // Write the data to the file
    fprintf(fp, "%lf,%lf,%lf,%lf,%lf,%lf,%lf\n", t, x[2], y[2], z[2], vx[2], vy[2], vz[2]);
  }

  // Close the file
  fclose(fp);

  return 0;
}