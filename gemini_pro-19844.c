//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of each planet
#define MASS_EARTH 5.972e24 // kg
#define MASS_MOON 7.348e22 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 3600 // s

// Define the initial positions and velocities of the planets
double x_earth[100], y_earth[100], z_earth[100];
double vx_earth, vy_earth, vz_earth;
double x_moon[100], y_moon[100], z_moon[100];
double vx_moon, vy_moon, vz_moon;
double posx_earth[100],posy_earth[100],posz_earth[100];
double posx_moon[100],posy_moon[100],posz_moon[100];

// Define the initial time
double t = 0;
int n=0;
// Main function
int main() {
  // Initialize the positions and velocities of the planets
  x_earth[0]=1000;
  y_earth[0]=2000;
  z_earth[0] = 3000;
 vx_earth = 0;
 vy_earth = 0;
 vz_earth = 0;
  x_moon[0]=200000;
  y_moon[0]=300000;
  z_moon[0] = 400000;
 vx_moon = 1000;
 vy_moon = 1000;
 vz_moon = 1000;
  

  // Open a file to store the positions of the planets
  FILE *fp = fopen("positions.txt", "w");

  // Simulate the motion of the planets
  while (t < 100000) {
    // Calculate the force on each planet from the other planet
    double fx_earth = -G * MASS_EARTH * MASS_MOON / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);
    double fy_earth = -G * MASS_EARTH * MASS_MOON / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);
    double fz_earth = -G * MASS_EARTH * MASS_MOON / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);

    double fx_moon = -G * MASS_MOON * MASS_EARTH / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);
    double fy_moon = -G * MASS_MOON * MASS_EARTH / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);
    double fz_moon = -G * MASS_MOON * MASS_EARTH / pow(pow(x_earth[n] - x_moon[n], 2) + pow(y_earth[n] - y_moon[n], 2) + pow(z_earth[n] - z_moon[n], 2), 1.5);
    // Update the positions and velocities of the planets
    vx_earth += fx_earth * DT / MASS_EARTH;
    vy_earth += fy_earth * DT / MASS_EARTH;
    vz_earth += fz_earth * DT / MASS_EARTH;

    vx_moon += fx_moon * DT / MASS_MOON;
    vy_moon += fy_moon * DT / MASS_MOON;
    vz_moon += fz_moon * DT / MASS_MOON;

    x_earth[n+1] = x_earth[n] + vx_earth * DT;
    y_earth[n+1] = y_earth[n] + vy_earth * DT;
    z_earth[n+1] = z_earth[n] + vz_earth * DT;

    x_moon[n+1] = x_moon[n] + vx_moon * DT;
    y_moon[n+1] = y_moon[n] + vy_moon * DT;
    z_moon[n+1] = z_moon[n] + vz_moon * DT;
    
    // Store the positions of the planets in a file
    fprintf(fp, "%f %f %f %f %f %f\n", x_earth[n], y_earth[n], z_earth[n], x_moon[n], y_moon[n], z_moon[n]);
    n=n+1;
    t += DT;
  }

  // Close the file
  fclose(fp);

  return 0;
}