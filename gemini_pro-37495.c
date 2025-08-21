//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of planets
#define NUM_PLANETS 10

// Define the mass of each planet
double planet_masses[NUM_PLANETS] = {
  0.330e24, // Mercury
  4.869e24, // Venus
  5.972e24, // Earth
  0.642e24, // Mars
  1898e24, // Jupiter
  568e24, // Saturn
  86e24, // Uranus
  102e24, // Neptune
  0.013e24, // Pluto
  0.002e24, // Moon
};

// Define the radius of each planet
double planet_radii[NUM_PLANETS] = {
  2.439e6, // Mercury
  6.052e6, // Venus
  6.371e6, // Earth
  3.396e6, // Mars
  71.492e6, // Jupiter
  60.268e6, // Saturn
  25.559e6, // Uranus
  24.764e6, // Neptune
  1.188e6, // Pluto
  1.737e6, // Moon
};

// Define the position of each planet
double planet_positions[NUM_PLANETS][3];

// Define the velocity of each planet
double planet_velocities[NUM_PLANETS][3];

// Initialize the positions and velocities of the planets
void initialize_planets() {
  // Set the initial position of each planet to a random point on the surface of the Earth
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < 3; j++) {
      planet_positions[i][j] = 2 * EARTH_RADIUS * ((double) rand() / (double) RAND_MAX) - EARTH_RADIUS;
    }
  }

  // Set the initial velocity of each planet to a random vector
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = 0; j < 3; j++) {
      planet_velocities[i][j] = 20000 * ((double) rand() / (double) RAND_MAX) - 10000;
    }
  }
}

// Calculate the gravitational force between two planets
double calculate_gravitational_force(double m1, double m2, double r) {
  return G * m1 * m2 / (r * r);
}

// Calculate the acceleration of a planet due to the gravitational force of all other planets
void calculate_acceleration(int planet_index) {
  // Initialize the acceleration of the planet to zero
  for (int i = 0; i < 3; i++) {
    planet_velocities[planet_index][i] = 0;
  }

  // Calculate the gravitational force between the planet and all other planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    if (i != planet_index) {
      // Calculate the distance between the two planets
      double dx = planet_positions[planet_index][0] - planet_positions[i][0];
      double dy = planet_positions[planet_index][1] - planet_positions[i][1];
      double dz = planet_positions[planet_index][2] - planet_positions[i][2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force between the two planets
      double f = calculate_gravitational_force(planet_masses[planet_index], planet_masses[i], r);

      // Calculate the acceleration due to the gravitational force
      double ax = f * dx / r;
      double ay = f * dy / r;
      double az = f * dz / r;

      // Add the acceleration to the planet's velocity
      planet_velocities[planet_index][0] += ax;
      planet_velocities[planet_index][1] += ay;
      planet_velocities[planet_index][2] += az;
    }
  }
}

// Update the position of a planet
void update_position(int planet_index) {
  // Update the position of the planet based on its velocity
  for (int i = 0; i < 3; i++) {
    planet_positions[planet_index][i] += planet_velocities[planet_index][i];
  }
}

// Main function
int main() {
  // Initialize the planets
  initialize_planets();

  // Simulate the motion of the planets for 1000 time steps
  for (int t = 0; t < 1000; t++) {
    // Calculate the acceleration of each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
      calculate_acceleration(i);
    }

    // Update the position of each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
      update_position(i);
    }
  }

  // Print the final positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planet_positions[i][0], planet_positions[i][1], planet_positions[i][2]);
  }

  return 0;
}