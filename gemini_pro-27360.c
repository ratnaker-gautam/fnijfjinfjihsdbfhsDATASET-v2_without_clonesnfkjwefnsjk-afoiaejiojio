//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the number of particles
#define N 1000

// Define the time step
#define DT 0.001

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius 10000
    x[i] = 10000 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);
    y[i] = 10000 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);
    z[i] = 10000 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);

    // Generate a random velocity within a sphere of radius 100
    vx[i] = 100 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);
    vy[i] = 100 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);
    vz[i] = 100 * (2.0 * ((double)rand() / (double)RAND_MAX) - 1.0);
  }
}

// Update the positions and velocities of the particles
void update() {
  // Calculate the force on each particle
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      // Calculate the distance between the two particles
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      double dz = z[i] - z[j];
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the force between the two particles
      double f = G * EARTH_MASS * EARTH_MASS / (r * r);

      // Calculate the acceleration on each particle
      double ax = f * dx / r;
      double ay = f * dy / r;
      double az = f * dz / r;

      // Update the velocities of the two particles
      vx[i] += ax * DT;
      vy[i] += ay * DT;
      vz[i] += az * DT;

      vx[j] -= ax * DT;
      vy[j] -= ay * DT;
      vz[j] -= az * DT;
    }
  }

  // Update the positions of the particles
  for (int i = 0; i < N; i++) {
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize();

  // Update the particles for 10000 time steps
  for (int i = 0; i < 10000; i++) {
    update();
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}