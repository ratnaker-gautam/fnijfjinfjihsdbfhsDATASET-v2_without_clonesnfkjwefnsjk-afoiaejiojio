//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of planets
#define NUM_PLANETS 10

// Define the planet masses
double planet_masses[NUM_PLANETS] = {0.330e24, 4.86e24, 5.97e24, 0.642e24, 1898e24, 568e24, 86.8e24, 102e24, 14.5e24, 1.9e24};

// Define the planet radii
double planet_radii[NUM_PLANETS] = {2.439e6, 6.052e6, 6.371e6, 3.396e6, 71.492e6, 60.268e6, 25.559e6, 24.764e6, 11.646e6, 6.9911e6};

// Define the planet positions
double planet_positions[NUM_PLANETS][3] = {{0, 0, 0}, {0, 0, 1.5e8}, {0, 0, 3e8}, {0, 0, 4.5e8}, {0, 0, 6e8}, {0, 0, 7.5e8}, {0, 0, 9e8}, {0, 0, 1.05e9}, {0, 0, 1.2e9}, {0, 0, 1.35e9}};

// Define the planet velocities
double planet_velocities[NUM_PLANETS][3] = {{0, 0, 0}, {0, 30000, 0}, {0, 25000, 0}, {0, 20000, 0}, {0, 15000, 0}, {0, 10000, 0}, {0, 5000, 0}, {0, 2500, 0}, {0, 1000, 0}, {0, 500, 0}};

// Define the timestep
double dt = 600;

// Main function
int main() {
  // Calculate the gravitational force between each pair of planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      // Calculate the distance between the two planets
      double dx = planet_positions[i][0] - planet_positions[j][0];
      double dy = planet_positions[i][1] - planet_positions[j][1];
      double dz = planet_positions[i][2] - planet_positions[j][2];
      double distance = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force between the two planets
      double force = G * planet_masses[i] * planet_masses[j] / (distance * distance);

      // Calculate the unit vector pointing from planet i to planet j
      double unit_vector[3] = {dx / distance, dy / distance, dz / distance};

      // Apply the force to planet i
      planet_velocities[i][0] += force * unit_vector[0] / planet_masses[i] * dt;
      planet_velocities[i][1] += force * unit_vector[1] / planet_masses[i] * dt;
      planet_velocities[i][2] += force * unit_vector[2] / planet_masses[i] * dt;

      // Apply the force to planet j
      planet_velocities[j][0] -= force * unit_vector[0] / planet_masses[j] * dt;
      planet_velocities[j][1] -= force * unit_vector[1] / planet_masses[j] * dt;
      planet_velocities[j][2] -= force * unit_vector[2] / planet_masses[j] * dt;
    }
  }

  // Update the planet positions
  for (int i = 0; i < NUM_PLANETS; i++) {
    planet_positions[i][0] += planet_velocities[i][0] * dt;
    planet_positions[i][1] += planet_velocities[i][1] * dt;
    planet_positions[i][2] += planet_velocities[i][2] * dt;
  }

  // Print the planet positions
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i, planet_positions[i][0], planet_positions[i][1], planet_positions[i][2]);
  }

  return 0;
}