//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define M_EARTH 5.972e24

// Define the radius of the Earth.
#define R_EARTH 6.371e6

// Define the time step.
#define DT 1

// Define the number of particles.
#define N 100

// Define the initial positions and velocities of the particles.
double x[N], y[N], z[N];
double vx[N], vy[N], vz[N];

// Define the main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the positions and velocities of the particles.
  for (int i = 0; i < N; i++) {
    x[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    y[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    z[i] = (rand() / (double)RAND_MAX - 0.5) * R_EARTH;
    vx[i] = (rand() / (double)RAND_MAX - 0.5) * 1e3;
    vy[i] = (rand() / (double)RAND_MAX - 0.5) * 1e3;
    vz[i] = (rand() / (double)RAND_MAX - 0.5) * 1e3;
  }

  // Integrate the equations of motion.
  for (int t = 0; t < 1000; t++) {
    // Calculate the gravitational force on each particle.
    for (int i = 0; i < N; i++) {
      double fx = 0, fy = 0, fz = 0;
      for (int j = 0; j < N; j++) {
        if (i != j) {
          double dx = x[i] - x[j];
          double dy = y[i] - y[j];
          double dz = z[i] - z[j];
          double r = sqrt(dx * dx + dy * dy + dz * dz);
          fx += -G * M_EARTH * dx / (r * r * r);
          fy += -G * M_EARTH * dy / (r * r * r);
          fz += -G * M_EARTH * dz / (r * r * r);
        }
      }

      // Update the velocity of the particle.
      vx[i] += fx * DT;
      vy[i] += fy * DT;
      vz[i] += fz * DT;
    }

    // Update the position of the particle.
    for (int i = 0; i < N; i++) {
      x[i] += vx[i] * DT;
      y[i] += vy[i] * DT;
      z[i] += vz[i] * DT;
    }
  }

  // Print the final positions of the particles.
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}