//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: intelligent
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
#define DT 0.01

// Define the number of particles
#define N 1000

// Define the mass of each particle
#define M 1.0

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the particles
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius R_EARTH
    x[i] = (2.0 * R_EARTH * (rand() / (RAND_MAX + 1.0))) - R_EARTH;
    y[i] = (2.0 * R_EARTH * (rand() / (RAND_MAX + 1.0))) - R_EARTH;
    z[i] = (2.0 * R_EARTH * (rand() / (RAND_MAX + 1.0))) - R_EARTH;

    // Generate a random velocity within a range of [-100, 100] m/s
    vx[i] = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;
    vy[i] = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;
    vz[i] = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;
  }
}

// Calculate the gravitational force between two particles
void calculate_force(double *fx, double *fy, double *fz, double x1, double y1, double z1, double x2, double y2, double z2) {
  // Calculate the distance between the particles
  double dx = x2 - x1;
  double dy = y2 - y1;
  double dz = z2 - z1;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the force
  *fx = -G * M * M * dx / (r * r * r);
  *fy = -G * M * M * dy / (r * r * r);
  *fz = -G * M * M * dz / (r * r * r);
}

// Update the positions and velocities of the particles
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Calculate the net force on the particle
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calculate_force(&fx, &fy, &fz, x[i], y[i], z[i], x[j], y[j], z[j]);
      }
    }

    // Update the velocity of the particle
    vx[i] += fx * DT / M;
    vy[i] += fy * DT / M;
    vz[i] += fz * DT / M;

    // Update the position of the particle
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize_particles();

  // Run the simulation for a specified number of time steps
  for (int i = 0; i < 10000; i++) {
    // Update the positions and velocities of the particles
    update_particles();

    // Print the positions of the particles
    for (int j = 0; j < N; j++) {
      printf("%f %f %f\n", x[j], y[j], z[j]);
    }
  }

  return 0;
}