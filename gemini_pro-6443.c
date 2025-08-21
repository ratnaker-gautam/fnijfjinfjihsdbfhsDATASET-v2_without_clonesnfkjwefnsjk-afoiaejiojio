//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the Earth in kilograms
#define MASS_OF_SUN 1.989e30
#define MASS_OF_EARTH 5.972e24

// Define the gravitational constant in m^3 kg^-1 s^-2
#define GRAVITATIONAL_CONSTANT 6.674e-11

// Define the time step in seconds
#define TIME_STEP 3600

// Define the initial positions and velocities of the Earth and the Sun
double earth_x = 0;
double earth_y = 0;
double earth_vx = 0;
double earth_vy = 30000;
double sun_x = 0;
double sun_y = 0;
double sun_vx = 0;
double sun_vy = 0;

// Main function
int main() {
  // Open a file to store the data
  FILE *fp = fopen("data.txt", "w");

  // Simulate the Solar System for 100 years
  for (int i = 0; i < 100 * 365 * 24; i++) {
    // Calculate the force between the Earth and the Sun
    double force_x = GRAVITATIONAL_CONSTANT * MASS_OF_EARTH * MASS_OF_SUN * (sun_x - earth_x) / pow(pow(sun_x - earth_x, 2) + pow(sun_y - earth_y, 2), 1.5);
    double force_y = GRAVITATIONAL_CONSTANT * MASS_OF_EARTH * MASS_OF_SUN * (sun_y - earth_y) / pow(pow(sun_x - earth_x, 2) + pow(sun_y - earth_y, 2), 1.5);
    // Calculate the acceleration of the Earth
    double earth_ax = force_x / MASS_OF_EARTH;
    double earth_ay = force_y / MASS_OF_EARTH;
    // Calculate the acceleration of the Sun
    double sun_ax = -force_x / MASS_OF_SUN;
    double sun_ay = -force_y / MASS_OF_SUN;
    // Update the positions and velocities of the Earth and the Sun
    earth_x += earth_vx * TIME_STEP + 0.5 * earth_ax * TIME_STEP * TIME_STEP;
    earth_y += earth_vy * TIME_STEP + 0.5 * earth_ay * TIME_STEP * TIME_STEP;
    earth_vx += earth_ax * TIME_STEP;
    earth_vy += earth_ay * TIME_STEP;
    sun_x += sun_vx * TIME_STEP + 0.5 * sun_ax * TIME_STEP * TIME_STEP;
    sun_y += sun_vy * TIME_STEP + 0.5 * sun_ay * TIME_STEP * TIME_STEP;
    sun_vx += sun_ax * TIME_STEP;
    sun_vy += sun_ay * TIME_STEP;
    // Write the data to the file
    fprintf(fp, "%f %f %f %f\n", earth_x, earth_y, sun_x, sun_y);
  }

  // Close the file
  fclose(fp);

  return 0;
}