//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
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
#define DT 1.0

// Define the number of particles.
#define N 100

// Define the initial positions and velocities of the particles.
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles.
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Set the initial position of the particle.
    x[i] = R_EARTH * (0.5 + 0.5 * cos(2 * M_PI * i / N));
    y[i] = R_EARTH * (0.5 + 0.5 * sin(2 * M_PI * i / N));
    z[i] = 0.0;

    // Set the initial velocity of the particle.
    vx[i] = 0.0;
    vy[i] = 0.0;
    vz[i] = 0.0;
  }
}

// Update the positions and velocities of the particles.
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration of the particle.
    double ax = 0.0, ay = 0.0, az = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        // Calculate the distance between the two particles.
        double dx = x[i] - x[j];
        double dy = y[i] - y[j];
        double dz = z[i] - z[j];
        double r = sqrt(dx * dx + dy * dy + dz * dz);

        // Calculate the force between the two particles.
        double f = G * M_EARTH * M_EARTH / (r * r);

        // Calculate the acceleration of the particle due to the force.
        ax += f * dx / r;
        ay += f * dy / r;
        az += f * dz / r;
      }
    }

    // Update the velocity of the particle.
    vx[i] += ax * DT;
    vy[i] += ay * DT;
    vz[i] += az * DT;

    // Update the position of the particle.
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Main function.
int main() {
  // Initialize the particles.
  init_particles();

  // Update the particles.
  for (int i = 0; i < 1000; i++) {
    update_particles();
  }

  // Print the positions of the particles.
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }

  return 0;
}