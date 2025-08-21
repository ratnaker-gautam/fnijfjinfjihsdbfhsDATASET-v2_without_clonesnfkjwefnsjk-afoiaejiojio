//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the Earth in Earth masses.
#define SUN_MASS 332946
#define EARTH_MASS 1

// Define the gravitational constant in AU^3/(Earth mass * day^2).
#define G 0.0002959122082855911

// Define the time step in days.
#define DT 1

// Define the number of days to simulate.
#define NUM_DAYS 365

// Define the initial positions and velocities of the Sun and the Earth.
double sun_pos[3] = {0, 0, 0};
double sun_vel[3] = {0, 0, 0};
double earth_pos[3] = {1, 0, 0};
double earth_vel[3] = {0, 1, 0};

// Main function.
int main() {
  // Open a file to write the simulation data to.
  FILE *fp = fopen("solar_system.txt", "w");

  // Simulate the solar system for the specified number of days.
  for (int i = 0; i < NUM_DAYS; i++) {
    // Calculate the gravitational force between the Sun and the Earth.
    double force[3];
    for (int j = 0; j < 3; j++) {
      force[j] = G * SUN_MASS * EARTH_MASS * (earth_pos[j] - sun_pos[j]) / pow(earth_pos[j] - sun_pos[j], 3);
    }

    // Update the velocities of the Sun and the Earth.
    for (int j = 0; j < 3; j++) {
      sun_vel[j] += force[j] * DT / SUN_MASS;
      earth_vel[j] -= force[j] * DT / EARTH_MASS;
    }

    // Update the positions of the Sun and the Earth.
    for (int j = 0; j < 3; j++) {
      sun_pos[j] += sun_vel[j] * DT;
      earth_pos[j] += earth_vel[j] * DT;
    }

    // Write the simulation data to the file.
    fprintf(fp, "%d %f %f %f\n", i, earth_pos[0], earth_pos[1], earth_pos[2]);
  }

  // Close the file.
  fclose(fp);

  return 0;
}