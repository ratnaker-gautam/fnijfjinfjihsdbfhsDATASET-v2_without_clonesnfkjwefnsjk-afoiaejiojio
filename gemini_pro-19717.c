//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram squared per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 1000

// Define the initial positions and velocities of the Earth and the Moon
double earth_x = 0;
double earth_y = 0;
double earth_vx = 0;
double earth_vy = 0;
double moon_x = 3.844e8;
double moon_y = 0;
double moon_vx = 0;
double moon_vy = 1200;

// Main function
int main() {
  // Open a file to store the data
  FILE *fp = fopen("data.csv", "w");
  fprintf(fp, "time,earth_x,earth_y,moon_x,moon_y\n");

  // Run the simulation for a specified number of time steps
  for (int i = 0; i < 10000; i++) {
    // Calculate the gravitational force between the Earth and the Moon
    double fx = G * EARTH_MASS * moon_x / pow(moon_x * moon_x + moon_y * moon_y, 1.5);
    double fy = G * EARTH_MASS * moon_y / pow(moon_x * moon_x + moon_y * moon_y, 1.5);

    // Update the positions and velocities of the Earth and the Moon
    earth_x += earth_vx * DT;
    earth_y += earth_vy * DT;
    moon_x += moon_vx * DT;
    moon_y += moon_vy * DT;
    earth_vx += fx * DT / EARTH_MASS;
    earth_vy += fy * DT / EARTH_MASS;
    moon_vx -= fx * DT / (3.326e23);  // Moon's mass
    moon_vy -= fy * DT / (3.326e23);

    // Write the data to the file
    fprintf(fp, "%d,%lf,%lf,%lf,%lf\n", i, earth_x, earth_y, moon_x, moon_y);
  }

  // Close the file
  fclose(fp);

  return 0;
}