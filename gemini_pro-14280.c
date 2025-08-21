//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kg
#define EARTH_MASS 5.972e24

// Define the gravitational constant in N m^2 / kg^2
#define G 6.674e-11

// Define the time step in seconds
#define DT 1

// Define the number of planets
#define NUM_PLANETS 10

// Define the mass of each planet in kg
double masses[NUM_PLANETS] = {1e24, 2e24, 3e24, 4e24, 5e24, 6e24, 7e24, 8e24, 9e24, 1e25};

// Define the initial positions of each planet in m
double positions[NUM_PLANETS][3] = {
    {0, 0, 0},
    {1e11, 0, 0},
    {2e11, 0, 0},
    {3e11, 0, 0},
    {4e11, 0, 0},
    {5e11, 0, 0},
    {6e11, 0, 0},
    {7e11, 0, 0},
    {8e11, 0, 0},
    {9e11, 0, 0}
};

// Define the initial velocities of each planet in m/s
double velocities[NUM_PLANETS][3] = {
    {0, 0, 0},
    {0, 1e3, 0},
    {0, 2e3, 0},
    {0, 3e3, 0},
    {0, 4e3, 0},
    {0, 5e3, 0},
    {0, 6e3, 0},
    {0, 7e3, 0},
    {0, 8e3, 0},
    {0, 9e3, 0}
};

// Calculate the force on each planet due to gravity
void calculate_forces(double positions[][3], double masses[], double forces[][3]) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < NUM_PLANETS; j++) {
      if (i == j) continue;

      double dx = positions[j][0] - positions[i][0];
      double dy = positions[j][1] - positions[i][1];
      double dz = positions[j][2] - positions[i][2];

      double r = sqrt(dx * dx + dy * dy + dz * dz);

      double f = G * masses[i] * masses[j] / (r * r);

      forces[i][0] += f * dx / r;
      forces[i][1] += f * dy / r;
      forces[i][2] += f * dz / r;
    }
  }
}

// Update the positions and velocities of each planet
void update_positions_and_velocities(double positions[][3], double velocities[][3], double forces[][3]) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < 3; j++) {
      positions[i][j] += velocities[i][j] * DT;
      velocities[i][j] += forces[i][j] / masses[i] * DT;
    }
  }
}

// Main function
int main() {
  // Allocate memory for the forces on each planet
  double forces[NUM_PLANETS][3];

  // Main simulation loop
  for (int i = 0; i < 1000; i++) {
    // Calculate the forces on each planet
    calculate_forces(positions, masses, forces);

    // Update the positions and velocities of each planet
    update_positions_and_velocities(positions, velocities, forces);

    // Print the positions of each planet
    for (int j = 0; j < NUM_PLANETS; j++) {
      printf("Planet %d: (%.2f, %.2f, %.2f)\n", j, positions[j][0], positions[j][1], positions[j][2]);
    }

    printf("\n");
  }

  return 0;
}