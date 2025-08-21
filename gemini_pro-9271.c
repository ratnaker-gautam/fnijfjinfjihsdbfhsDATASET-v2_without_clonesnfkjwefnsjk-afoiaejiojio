//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass and radius of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1.0 // s

// Define the number of particles
#define N 100

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    // Randomly generate the initial positions of the particles
    x[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * EARTH_RADIUS;
    y[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * EARTH_RADIUS;
    z[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * EARTH_RADIUS;

    // Randomly generate the initial velocities of the particles
    vx[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * 100.0; // m/s
    vy[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * 100.0; // m/s
    vz[i] = (2.0 * (double)rand() / RAND_MAX - 1.0) * 100.0; // m/s
  }
}

// Calculate the gravitational force between two particles
void calculate_force(double *f, double *r, double m1, double m2) {
  // Calculate the distance between the two particles
 // double r = sqrt(x2 - x1)*(x2 - x1) + (y2 - y1)*(y2 - y1) + (z2 - z1)*(z2 - z1);
  // Calculate the gravitational force between the two particles
  *f = G * m1 * m2 / pow(*r, 2);
}

// Update the positions and velocities of the particles
void update() {
  // Calculate the gravitational force between each pair of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      // Calculate the distance between the two particles
       double r = sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]) + (z[i] - z[j]) * (z[i] - z[j]));
      // Calculate the gravitational force between the two particles
      double f;
      calculate_force(&f, &r, 1.0, 1.0);

      // Update the accelerations of the two particles
      double ax = f * (x[j] - x[i]) / r;
      double ay = f * (y[j] - y[i]) / r;
      double az = f * (z[j] - z[i]) / r;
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
  // Initialize the positions and velocities of the particles
  initialize();

  // Simulate the motion of the particles for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the positions and velocities of the particles
    update();

    // Print the positions of the particles
    for (int i = 0; i < N; i++) {
      printf("(%f, %f, %f)\n", x[i], y[i], z[i]);
    }
  }

  return 0;
}