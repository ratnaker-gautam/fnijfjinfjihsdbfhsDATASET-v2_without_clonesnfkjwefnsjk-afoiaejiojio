//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M 5.972e24

// Define the time step
#define dt 0.01

// Define the number of particles
#define N 1000

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the particles
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Generate random positions within a cube of side length 100
    x[i] = 100 * (drand48() - 0.5);
    y[i] = 100 * (drand48() - 0.5);
    z[i] = 100 * (drand48() - 0.5);

    // Generate random velocities within a range of [-10, 10]
    vx[i] = 10 * (drand48() - 0.5);
    vy[i] = 10 * (drand48() - 0.5);
    vz[i] = 10 * (drand48() - 0.5);
  }
}

// Update the positions and velocities of the particles
void update_particles() {
  // Calculate the gravitational force between each pair of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      // Calculate the distance between the particles
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      double dz = z[i] - z[j];
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force
      double f = G * M * M / (r * r);

      // Calculate the acceleration of each particle
      double ax = f * dx / r;
      double ay = f * dy / r;
      double az = f * dz / r;

      // Update the velocities of the particles
      vx[i] += ax * dt;
      vy[i] += ay * dt;
      vz[i] += az * dt;

      // Update the positions of the particles
      x[i] += vx[i] * dt;
      y[i] += vy[i] * dt;
      z[i] += vz[i] * dt;
    }
  }
}

// Main function
int main() {
  // Initialize the particles
  init_particles();

  // Update the particles for a number of time steps
  for (int i = 0; i < 1000; i++) {
    update_particles();
  }

  // Print the positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}