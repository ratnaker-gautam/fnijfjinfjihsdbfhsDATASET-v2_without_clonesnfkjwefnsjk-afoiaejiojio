//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the mass of the particle
#define MASS 1.0

// Define the gravitational constant
#define G 9.81

// Define the time step
#define DT 0.01

// Define the number of particles
#define N 100

// Define the size of the simulation box
#define SIZE 10

// Define the initial positions and velocities of the particles
double x[N], y[N], z[N], vx[N], vy[N], vz[N];

// Initialize the positions and velocities of the particles
void init() {
  for (int i = 0; i < N; i++) {
    x[i] = (double)rand() / RAND_MAX * SIZE;
    y[i] = (double)rand() / RAND_MAX * SIZE;
    z[i] = (double)rand() / RAND_MAX * SIZE;
    vx[i] = 0.0;
    vy[i] = 0.0;
    vz[i] = 0.0;
  }
}

// Update the positions and velocities of the particles
void update() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i != j) {
        // Calculate the distance between the two particles
        double dx = x[i] - x[j];
        double dy = y[i] - y[j];
        double dz = z[i] - z[j];
        double r = sqrt(dx * dx + dy * dy + dz * dz);

        // Calculate the force between the two particles
        double f = G * MASS * MASS / (r * r);

        // Update the velocities of the two particles
        vx[i] += f * dx / MASS * DT;
        vy[i] += f * dy / MASS * DT;
        vz[i] += f * dz / MASS * DT;
      }
    }

    // Update the positions of the particles
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Output the positions of the particles
void output() {
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", x[i], y[i], z[i]);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the positions and velocities of the particles
  init();

  // Update the positions and velocities of the particles for a number of time steps
  for (int i = 0; i < 1000; i++) {
    update();
  }

  // Output the positions of the particles
  output();

  return 0;
}