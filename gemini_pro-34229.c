//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun and earth
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 100

// Define the number of planets
#define NUM_PLANETS 8

// Define the initial positions and velocities of the planets
double planets[NUM_PLANETS][6] = {
  {0, 0, 0, 0, 0, 0}, // Sun
  {0.387e12, 0, 0, 0, 29.78e3, 0}, // Mercury
  {0.723e12, 0, 0, 0, 24.13e3, 0}, // Venus
  {1.082e12, 0, 0, 0, 23.48e3, 0}, // Earth
  {1.524e12, 0, 0, 0, 18.52e3, 0}, // Mars
  {2.487e12, 0, 0, 0, 13.07e3, 0}, // Jupiter
  {3.005e12, 0, 0, 0, 9.69e3, 0}, // Saturn
  {4.504e12, 0, 0, 0, 6.81e3, 0}  // Uranus
};

// Update the positions and velocities of the planets
void update_planets() {
  for (int i = 1; i < NUM_PLANETS; i++) {
    // Calculate the force on the planet from the sun
    double force_x = G * SUN_MASS * planets[i][0] / pow(planets[i][0]*planets[i][0] + planets[i][1]*planets[i][1] + planets[i][2]*planets[i][2], 1.5);
    double force_y = G * SUN_MASS * planets[i][1] / pow(planets[i][0]*planets[i][0] + planets[i][1]*planets[i][1] + planets[i][2]*planets[i][2], 1.5);
    double force_z = G * SUN_MASS * planets[i][2] / pow(planets[i][0]*planets[i][0] + planets[i][1]*planets[i][1] + planets[i][2]*planets[i][2], 1.5);

    // Update the velocity of the planet
    planets[i][3] += force_x / EARTH_MASS * DT;
    planets[i][4] += force_y / EARTH_MASS * DT;
    planets[i][5] += force_z / EARTH_MASS * DT;

    // Update the position of the planet
    planets[i][0] += planets[i][3] * DT;
    planets[i][1] += planets[i][4] * DT;
    planets[i][2] += planets[i][5] * DT;
  }
}

// Print the positions of the planets
void print_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%f %f %f\n", planets[i][0], planets[i][1], planets[i][2]);
  }
}

int main() {
  // Update the planets for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_planets();
  }

  // Print the positions of the planets
  print_planets();

  return 0;
}