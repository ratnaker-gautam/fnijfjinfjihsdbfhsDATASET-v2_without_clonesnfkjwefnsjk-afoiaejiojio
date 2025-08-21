//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: secure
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
#define N 1000

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    // Generate random positions within a sphere of radius 1000 km
    x[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 1000e3;
    y[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 1000e3;
    z[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 1000e3;

    // Generate random velocities within a range of -100 to 100 m/s
    vx[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 100;
    vy[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 100;
    vz[i] = (2.0 * (double)rand() / (double)RAND_MAX - 1.0) * 100;
  }
}

// Calculate the gravitational force between two particles
void calculate_force(int i, int j) {
  // Calculate the distance between the particles
  double dx = x[i] - x[j];
  double dy = y[i] - y[j];
  double dz = z[i] - z[j];
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * EARTH_MASS * EARTH_MASS / (r * r);

  // Calculate the unit vector in the direction of the force
  double ux = dx / r;
  double uy = dy / r;
  double uz = dz / r;

  // Calculate the force on particle i due to particle j
  vx[i] += f * ux * DT;
  vy[i] += f * uy * DT;
  vz[i] += f * uz * DT;
}

// Update the positions and velocities of the particles
void update() {
  // Calculate the gravitational force between all pairs of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calculate_force(i, j);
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

  // Run the simulation for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the positions and velocities of the particles
    update();

    // Print the positions of the particles
    for (int j = 0; j < N; j++) {
      printf("%lf %lf %lf\n", x[j], y[j], z[j]);
    }
  }

  return 0;
}