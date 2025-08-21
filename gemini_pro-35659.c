//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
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
#define N 100

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    x[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    y[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    z[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    vx[i] = (rand() / (double)RAND_MAX - 0.5) * 100.0;
    vy[i] = (rand() / (double)RAND_MAX - 0.5) * 100.0;
    vz[i] = (rand() / (double)RAND_MAX - 0.5) * 100.0;
  }
}

// Update the positions and velocities of the particles
void update() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration of the particle
    double ax = 0.0, ay = 0.0, az = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        double dx = x[j] - x[i];
        double dy = y[j] - y[i];
        double dz = z[j] - z[i];
        double r2 = dx * dx + dy * dy + dz * dz;
        double r = sqrt(r2);
        double a = G * M_EARTH / (r2 * r);
        ax += a * dx / r;
        ay += a * dy / r;
        az += a * dz / r;
      }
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
  // Initialize the particles
  initialize();

  // Update the particles for a number of time steps
  for (int i = 0; i < 1000; i++) {
    update();
  }

  // Print the positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}