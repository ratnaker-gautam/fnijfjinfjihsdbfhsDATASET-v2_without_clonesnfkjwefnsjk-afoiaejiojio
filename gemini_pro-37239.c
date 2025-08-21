//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: authentic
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
#define N 100

// Define the particle mass
#define PARTICLE_MASS 1 // kg

// Define the particle radius
#define PARTICLE_RADIUS 0.1 // m

// Define the particle positions and velocities
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the particle positions and velocities
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    // Randomize the particle positions within a sphere of radius 1000 m
    x[i] = 1000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
    y[i] = 1000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
    z[i] = 1000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);

    // Randomize the particle velocities within a range of -100 to 100 m/s
    vx[i] = 100 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
    vy[i] = 100 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
    vz[i] = 100 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
  }
}

// Calculate the gravitational force between two particles
void calculate_force(int i, int j) {
  // Calculate the distance between the two particles
  double dx = x[i] - x[j];
  double dy = y[i] - y[j];
  double dz = z[i] - z[j];
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * PARTICLE_MASS * PARTICLE_MASS / (r * r);

  // Calculate the force vector
  double fx = f * dx / r;
  double fy = f * dy / r;
  double fz = f * dz / r;

  // Add the force to the first particle
  vx[i] += fx * DT / PARTICLE_MASS;
  vy[i] += fy * DT / PARTICLE_MASS;
  vz[i] += fz * DT / PARTICLE_MASS;

  // Add the force to the second particle
  vx[j] -= fx * DT / PARTICLE_MASS;
  vy[j] -= fy * DT / PARTICLE_MASS;
  vz[j] -= fz * DT / PARTICLE_MASS;
}

// Update the particle positions and velocities
void update_particles() {
  // Update the positions
  for (int i = 0; i < N; i++) {
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }

  // Update the velocities
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calculate_force(i, j);
    }
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize_particles();

  // Update the particles for 1000 time steps
  for (int t = 0; t < 1000; t++) {
    update_particles();
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("x[%d]: %f\n", i, x[i]);
    printf("y[%d]: %f\n", i, y[i]);
    printf("z[%d]: %f\n\n", i, z[i]);
  }

  return 0;
}