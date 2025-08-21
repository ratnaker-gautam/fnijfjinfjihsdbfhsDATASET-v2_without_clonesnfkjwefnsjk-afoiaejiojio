//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the sun and the planets
#define SUN_MASS 1.989e30 // kg
#define EARTH_MASS 5.97e24 // kg
#define MARS_MASS 6.42e23 // kg
#define JUPITER_MASS 1.898e27 // kg
#define SATURN_MASS 5.68e26 // kg
#define URANUS_MASS 8.68e25 // kg
#define NEPTUNE_MASS 1.02e26 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 3600 // s

// Define the number of planets
#define NUM_PLANETS 8

// Define the positions and velocities of the planets
double positions[NUM_PLANETS][3];
double velocities[NUM_PLANETS][3];

// Initialize the positions and velocities of the planets
void initialize_planets() {
  // Sun
  positions[0][0] = 0;
  positions[0][1] = 0;
  positions[0][2] = 0;
  velocities[0][0] = 0;
  velocities[0][1] = 0;
  velocities[0][2] = 0;

  // Earth
  positions[1][0] = 1.5e11;
  positions[1][1] = 0;
  positions[1][2] = 0;
  velocities[1][0] = 0;
  velocities[1][1] = 30000;
  velocities[1][2] = 0;

  // Mars
  positions[2][0] = 2.4e11;
  positions[2][1] = 0;
  positions[2][2] = 0;
  velocities[2][0] = 0;
  velocities[2][1] = 24000;
  velocities[2][2] = 0;

  // Jupiter
  positions[3][0] = 7.78e11;
  positions[3][1] = 0;
  positions[3][2] = 0;
  velocities[3][0] = 0;
  velocities[3][1] = 13000;
  velocities[3][2] = 0;

  // Saturn
  positions[4][0] = 1.43e12;
  positions[4][1] = 0;
  positions[4][2] = 0;
  velocities[4][0] = 0;
  velocities[4][1] = 9000;
  velocities[4][2] = 0;

  // Uranus
  positions[5][0] = 2.87e12;
  positions[5][1] = 0;
  positions[5][2] = 0;
  velocities[5][0] = 0;
  velocities[5][1] = 6800;
  velocities[5][2] = 0;

  // Neptune
  positions[6][0] = 4.5e12;
  positions[6][1] = 0;
  positions[6][2] = 0;
  velocities[6][0] = 0;
  velocities[6][1] = 5400;
  velocities[6][2] = 0;
}

// Calculate the force on each planet due to the sun and the other planets
void calculate_forces() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    // Calculate the force on planet i due to the sun
    double force_x = 0;
    double force_y = 0;
    double force_z = 0;
    for (int j = 0; j < 3; j++) {
      force_x += G * SUN_MASS * (positions[i][j] - positions[0][j]) / pow(pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2), 1.5);
      force_y += G * SUN_MASS * (positions[i][j] - positions[0][j]) / pow(pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2), 1.5);
      force_z += G * SUN_MASS * (positions[i][j] - positions[0][j]) / pow(pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2) + pow(positions[i][j] - positions[0][j], 2), 1.5);
    }

    // Calculate the force on planet i due to the other planets
    for (int j = 0; j < NUM_PLANETS; j++) {
      if (i != j) {
        for (int k = 0; k < 3; k++) {
          force_x += G * positions[j][k] * (positions[i][k] - positions[j][k]) / pow(pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2), 1.5);
          force_y += G * positions[j][k] * (positions[i][k] - positions[j][k]) / pow(pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2), 1.5);
          force_z += G * positions[j][k] * (positions[i][k] - positions[j][k]) / pow(pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2) + pow(positions[i][k] - positions[j][k], 2), 1.5);
        }
      }
    }

    // Update the velocities of planet i
    velocities[i][0] += force_x * DT / positions[i][0];
    velocities[i][1] += force_y * DT / positions[i][1];
    velocities[i][2] += force_z * DT / positions[i][2];
  }
}

// Update the positions of the planets
void update_positions() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < 3; j++) {
      positions[i][j] += velocities[i][j] * DT;
    }
  }
}

// Main function
int main() {
  // Initialize the planets
  initialize_planets();

  // Simulate the solar system for 1000 years
  for (int i = 0; i < 1000 * 365 * 24; i++) {
    // Calculate the forces on the planets
    calculate_forces();

    // Update the positions of the planets
    update_positions();
  }

  // Print the final positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
  }

  return 0;
}