//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: visionary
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
    x[i] = (rand() / (double)RAND_MAX - 0.5) * 1e8;
    y[i] = (rand() / (double)RAND_MAX - 0.5) * 1e8;
    z[i] = (rand() / (double)RAND_MAX - 0.5) * 1e8;
    vx[i] = (rand() / (double)RAND_MAX - 0.5) * 1000;
    vy[i] = (rand() / (double)RAND_MAX - 0.5) * 1000;
    vz[i] = (rand() / (double)RAND_MAX - 0.5) * 1000;
  }
}

// Compute the gravitational force between two particles
void compute_force(int i, int j, double *fx, double *fy, double *fz) {
  double dx = x[j] - x[i];
  double dy = y[j] - y[i];
  double dz = z[j] - z[i];
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  *fx = G * M * M * dx / (r * r * r);
  *fy = G * M * M * dy / (r * r * r);
  *fz = G * M * M * dz / (r * r * r);
}

// Update the positions and velocities of the particles
void update() {
  for (int i = 0; i < N; i++) {
    double fx = 0, fy = 0, fz = 0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        compute_force(i, j, &fx, &fy, &fz);
      }
    }
    vx[i] += fx * DT / M;
    vy[i] += fy * DT / M;
    vz[i] += fz * DT / M;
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
  for (int i = 0; i < 10000; i++) {
    update();
  }

  // Print the positions and velocities of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f %f %f %f\n", x[i], y[i], z[i], vx[i], vy[i], vz[i]);
  }

  return 0;
}