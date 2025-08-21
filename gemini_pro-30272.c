//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1.0

// Define the number of particles
#define N 100

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N];
double vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Generate random positions and velocities
    x[i] = (2.0 * R_EARTH) * ((double)rand() / (double)RAND_MAX) - R_EARTH;
    y[i] = (2.0 * R_EARTH) * ((double)rand() / (double)RAND_MAX) - R_EARTH;
    z[i] = (2.0 * R_EARTH) * ((double)rand() / (double)RAND_MAX) - R_EARTH;
    vx[i] = 100.0 * ((double)rand() / (double)RAND_MAX);
    vy[i] = 100.0 * ((double)rand() / (double)RAND_MAX);
    vz[i] = 100.0 * ((double)rand() / (double)RAND_MAX);
  }
}

// Calculate the gravitational force between two particles
void calc_force(int i, int j, double *fx, double *fy, double *fz) {
  // Calculate the distance between the particles
  double dx = x[i] - x[j];
  double dy = y[i] - y[j];
  double dz = z[i] - z[j];
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * M_EARTH * M_EARTH / (r * r);

  // Calculate the force components
  *fx = f * dx / r;
  *fy = f * dy / r;
  *fz = f * dz / r;
}

// Update the positions and velocities of the particles
void update_particles() {
  // Calculate the gravitational forces between all pairs of particles
  for (int i = 0; i < N; i++) {
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calc_force(i, j, &fx, &fy, &fz);
      }
    }

    // Update the positions and velocities of the particles
    x[i] += vx[i] * DT + 0.5 * fx * DT * DT;
    y[i] += vy[i] * DT + 0.5 * fy * DT * DT;
    z[i] += vz[i] * DT + 0.5 * fz * DT * DT;
    vx[i] += fx * DT;
    vy[i] += fy * DT;
    vz[i] += fz * DT;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the particles
  init_particles();

  // Run the simulation for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the positions and velocities of the particles
    update_particles();

    // Print the positions of the particles
    for (int j = 0; j < N; j++) {
      printf("%lf %lf %lf\n", x[j], y[j], z[j]);
    }
    printf("\n");
  }

  return 0;
}