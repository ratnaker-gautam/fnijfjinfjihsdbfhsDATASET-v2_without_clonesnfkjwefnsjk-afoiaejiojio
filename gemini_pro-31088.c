//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1.0

// Define the number of particles
#define N 1000

// Define the mass of each particle
#define M 1.0

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    x[i] = (rand() / (RAND_MAX + 1.0)) * R_EARTH;
    y[i] = (rand() / (RAND_MAX + 1.0)) * R_EARTH;
    z[i] = (rand() / (RAND_MAX + 1.0)) * R_EARTH;
    vx[i] = (rand() / (RAND_MAX + 1.0)) * 100.0;
    vy[i] = (rand() / (RAND_MAX + 1.0)) * 100.0;
    vz[i] = (rand() / (RAND_MAX + 1.0)) * 100.0;
  }
}

// Calculate the gravitational force between two particles
void calculate_force(int i, int j) {
  // Calculate the distance between the two particles
  double dx = x[i] - x[j];
  double dy = y[i] - y[j];
  double dz = z[i] - z[j];
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force between the two particles
  double f = G * M * M / (r * r);

  // Calculate the direction of the gravitational force
  double fx = f * dx / r;
  double fy = f * dy / r;
  double fz = f * dz / r;

  // Apply the gravitational force to the two particles
  vx[i] += fx * DT / M;
  vy[i] += fy * DT / M;
  vz[i] += fz * DT / M;
  vx[j] -= fx * DT / M;
  vy[j] -= fy * DT / M;
  vz[j] -= fz * DT / M;
}

// Update the positions and velocities of the particles
void update() {
  // Calculate the gravitational force between each pair of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calculate_force(i, j);
    }
  }

  // Update the positions and velocities of the particles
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

  // Update the positions and velocities of the particles
  for (int i = 0; i < 1000; i++) {
    update();
  }

  // Print the final positions and velocities of the particles
  for (int i = 0; i < N; i++) {
    printf("x[%d] = %f, y[%d] = %f, z[%d] = %f, vx[%d] = %f, vy[%d] = %f, vz[%d] = %f\n", i, x[i], i, y[i], i, z[i], i, vx[i], i, vy[i], i, vz[i]);
  }

  return 0;
}