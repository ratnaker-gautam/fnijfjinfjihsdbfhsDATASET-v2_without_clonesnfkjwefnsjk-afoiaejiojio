//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant
#define G 6.67408e-11 // m^3 kg^-1 s^-2

// Define the mass of the Earth
#define EARTH_MASS 5.972e24 // kg

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6 // m

// Define the time step
#define DT 0.01 // s

// Define the number of time steps
#define NUM_STEPS 1000

// Define the number of particles
#define NUM_PARTICLES 100

// Define the initial positions and velocities of the particles
double positions[NUM_PARTICLES][3];
double velocities[NUM_PARTICLES][3];

// Initialize the positions and velocities of the particles
void initialize_particles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    // Randomly generate the initial position of the particle
    positions[i][0] = (double)rand() / RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
    positions[i][1] = (double)rand() / RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;
    positions[i][2] = (double)rand() / RAND_MAX * 2 * EARTH_RADIUS - EARTH_RADIUS;

    // Randomly generate the initial velocity of the particle
    velocities[i][0] = (double)rand() / RAND_MAX * 200 - 100;
    velocities[i][1] = (double)rand() / RAND_MAX * 200 - 100;
    velocities[i][2] = (double)rand() / RAND_MAX * 200 - 100;
  }
}

// Update the positions and velocities of the particles
void update_particles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    // Calculate the acceleration of the particle
    double acceleration[3];
    for (int j = 0; j < NUM_PARTICLES; j++) {
      if (i == j) {
        continue;
      }

      // Calculate the distance between the particle and the other particle
      double distance[3];
      distance[0] = positions[j][0] - positions[i][0];
      distance[1] = positions[j][1] - positions[i][1];
      distance[2] = positions[j][2] - positions[i][2];

      // Calculate the magnitude of the distance
      double distance_magnitude = sqrt(distance[0] * distance[0] + distance[1] * distance[1] + distance[2] * distance[2]);

      // Calculate the unit vector pointing from the particle to the other particle
      double unit_vector[3];
      unit_vector[0] = distance[0] / distance_magnitude;
      unit_vector[1] = distance[1] / distance_magnitude;
      unit_vector[2] = distance[2] / distance_magnitude;

      // Calculate the gravitational force between the particle and the other particle
      double force[3];
      force[0] = -G * EARTH_MASS * unit_vector[0] / pow(distance_magnitude, 3);
      force[1] = -G * EARTH_MASS * unit_vector[1] / pow(distance_magnitude, 3);
      force[2] = -G * EARTH_MASS * unit_vector[2] / pow(distance_magnitude, 3);

      // Add the gravitational force to the acceleration of the particle
      acceleration[0] += force[0];
      acceleration[1] += force[1];
      acceleration[2] += force[2];
    }

    // Update the velocity of the particle
    velocities[i][0] += acceleration[0] * DT;
    velocities[i][1] += acceleration[1] * DT;
    velocities[i][2] += acceleration[2] * DT;

    // Update the position of the particle
    positions[i][0] += velocities[i][0] * DT;
    positions[i][1] += velocities[i][1] * DT;
    positions[i][2] += velocities[i][2] * DT;
  }
}

// Print the positions of the particles
void print_particles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, positions[i][0], positions[i][1], positions[i][2]);
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the particles
  initialize_particles();

  // Update the particles
  for (int i = 0; i < NUM_STEPS; i++) {
    update_particles();
  }

  // Print the positions of the particles
  print_particles();

  return 0;
}