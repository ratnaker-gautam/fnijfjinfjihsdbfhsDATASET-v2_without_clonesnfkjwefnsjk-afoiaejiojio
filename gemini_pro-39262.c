//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the planet in kilograms
#define MASS 5.972e24

// Define the gravitational constant in newtons per kilogram squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 1

// Define the number of particles
#define N 1000

// Define the size of the simulation box in meters
#define SIZE 1e6

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    // Generate a random position within the simulation box
    x[i] = (double)rand() / RAND_MAX * SIZE;
    y[i] = (double)rand() / RAND_MAX * SIZE;
    z[i] = (double)rand() / RAND_MAX * SIZE;

    // Generate a random velocity
    vx[i] = (double)rand() / RAND_MAX * 100;
    vy[i] = (double)rand() / RAND_MAX * 100;
    vz[i] = (double)rand() / RAND_MAX * 100;
  }
}

// Compute the gravitational force on a particle
void compute_force(int i) {
  // Reset the force on the particle
  double fx = 0, fy = 0, fz = 0;

  // Compute the force due to all other particles
  for (int j = 0; j < N; j++) {
    if (i == j) continue;

    // Compute the distance between the particles
    double dx = x[i] - x[j];
    double dy = y[i] - y[j];
    double dz = z[i] - z[j];
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Compute the force
    double f = G * MASS * MASS / (r * r);

    // Add the force to the particle
    fx += f * dx / r;
    fy += f * dy / r;
    fz += f * dz / r;
  }

  // Store the force in the particle
  vx[i] += fx * DT / MASS;
  vy[i] += fy * DT / MASS;
  vz[i] += fz * DT / MASS;
}

// Update the positions of the particles
void update() {
  for (int i = 0; i < N; i++) {
    // Update the position of the particle
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;

    // Apply periodic boundary conditions
    if (x[i] < 0) x[i] += SIZE;
    if (x[i] > SIZE) x[i] -= SIZE;
    if (y[i] < 0) y[i] += SIZE;
    if (y[i] > SIZE) y[i] -= SIZE;
    if (z[i] < 0) z[i] += SIZE;
    if (z[i] > SIZE) z[i] -= SIZE;
  }
}

// Main function
int main() {
  // Initialize the simulation
  initialize();

  // Run the simulation
  for (int i = 0; i < 1000; i++) {
    // Compute the force on each particle
    for (int j = 0; j < N; j++) {
      compute_force(j);
    }

    // Update the positions of the particles
    update();
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}