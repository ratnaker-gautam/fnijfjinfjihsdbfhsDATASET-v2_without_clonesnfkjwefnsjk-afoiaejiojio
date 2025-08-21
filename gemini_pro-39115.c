//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass and radius of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1 // s

// Define the number of particles
#define NUM_PARTICLES 1000

// Define the initial positions and velocities of the particles
double particles[NUM_PARTICLES][6];

// Initialize the particles
void init_particles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    // Set the initial position of the particle
    particles[i][0] = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
    particles[i][1] = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
    particles[i][2] = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;

    // Set the initial velocity of the particle
    particles[i][3] = (rand() / (double)RAND_MAX - 0.5) * 1000;
    particles[i][4] = (rand() / (double)RAND_MAX - 0.5) * 1000;
    particles[i][5] = (rand() / (double)RAND_MAX - 0.5) * 1000;
  }
}

// Update the positions and velocities of the particles
void update_particles() {
  for (int i = 0; i < NUM_PARTICLES; i++) {
    // Calculate the gravitational force on the particle
    double fx = 0;
    double fy = 0;
    double fz = 0;
    for (int j = 0; j < NUM_PARTICLES; j++) {
      if (i == j) { continue; }
      double dx = particles[j][0] - particles[i][0];
      double dy = particles[j][1] - particles[i][1];
      double dz = particles[j][2] - particles[i][2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * EARTH_MASS * particles[j][3] / (r * r);
      fx += f * dx / r;
      fy += f * dy / r;
      fz += f * dz / r;
    }

    // Update the velocity of the particle
    particles[i][3] += fx * DT / EARTH_MASS;
    particles[i][4] += fy * DT / EARTH_MASS;
    particles[i][5] += fz * DT / EARTH_MASS;

    // Update the position of the particle
    particles[i][0] += particles[i][3] * DT;
    particles[i][1] += particles[i][4] * DT;
    particles[i][2] += particles[i][5] * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  init_particles();

  // Update the particles for a number of time steps
  for (int i = 0; i < 10000; i++) {
    update_particles();
  }

  // Print the final positions of the particles
  for (int i = 0; i < NUM_PARTICLES; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i][0], particles[i][1], particles[i][2]);
  }

  return 0;
}