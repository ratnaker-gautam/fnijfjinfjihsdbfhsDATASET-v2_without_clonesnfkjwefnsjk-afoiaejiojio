//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the timestep
#define DT 3600

// Define the number of particles
#define N 1000

// Define the initial conditions
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the initial conditions
void init() {
  for (int i = 0; i < N; i++) {
    // Randomize the initial positions
    x[i] = (rand() / RAND_MAX - 0.5) * 2 * R_EARTH;
    y[i] = (rand() / RAND_MAX - 0.5) * 2 * R_EARTH;
    z[i] = (rand() / RAND_MAX - 0.5) * 2 * R_EARTH;

    // Randomize the initial velocities
    vx[i] = (rand() / RAND_MAX - 0.5) * 200;
    vy[i] = (rand() / RAND_MAX - 0.5) * 200;
    vz[i] = (rand() / RAND_MAX - 0.5) * 200;
  }
}

// Update the positions and velocities of the particles
void update() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration of the particle
    double ax = 0, ay = 0, az = 0;
    for (int j = 0; j < N; j++) {
      if (i == j) continue;

      // Calculate the distance between the particles
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      double dz = z[i] - z[j];

      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force between the particles
      double f = G * M_EARTH * M_EARTH / (r * r * r);

      // Calculate the acceleration of the particle
      ax += f * dx / r;
      ay += f * dy / r;
      az += f * dz / r;
    }

    // Update the velocity of the particle
    vx[i] += ax * DT;
    vy[i] += ay * DT;
    vz[i] += az * DT;

    // Update the position of the particle
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the initial conditions
  init();

  // Update the positions and velocities of the particles
  for (int i = 0; i < 10000; i++) {
    update();
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}