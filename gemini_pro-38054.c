//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the earth
#define M 5.972e24

// Define the radius of the earth
#define R 6.371e6

// Define the time step
#define DT 1

// Define the number of particles
#define N 100

// Define the particle mass
#define m 1

// Define the particle position
double x[N], y[N], z[N];

// Define the particle velocity
double vx[N], vy[N], vz[N];

// Define the particle acceleration
double ax[N], ay[N], az[N];

// Define the force between particles
double fx[N][N], fy[N][N], fz[N][N];

// Initialize the particles
void initialize() {
  for (int i = 0; i < N; i++) {
    x[i] = R * (rand() / (double)RAND_MAX - 0.5);
    y[i] = R * (rand() / (double)RAND_MAX - 0.5);
    z[i] = R * (rand() / (double)RAND_MAX - 0.5);
    vx[i] = 0;
    vy[i] = 0;
    vz[i] = 0;
    ax[i] = 0;
    ay[i] = 0;
    az[i] = 0;
  }
}

// Calculate the force between particles
void calculate_force() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      double dz = z[i] - z[j];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * m * m / (r * r);
      fx[i][j] = f * dx / r;
      fy[i][j] = f * dy / r;
      fz[i][j] = f * dz / r;
      fx[j][i] = -fx[i][j];
      fy[j][i] = -fy[i][j];
      fz[j][i] = -fz[i][j];
    }
  }
}

// Update the particle positions and velocities
void update() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration
    ax[i] = 0;
    ay[i] = 0;
    az[i] = 0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        ax[i] += fx[i][j] / m;
        ay[i] += fy[i][j] / m;
        az[i] += fz[i][j] / m;
      }
    }
    // Update the velocity
    vx[i] += ax[i] * DT;
    vy[i] += ay[i] * DT;
    vz[i] += az[i] * DT;
    // Update the position
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize();

  // Calculate the force between particles
  calculate_force();

  // Update the particle positions and velocities
  update();

  // Print the particle positions and velocities
  for (int i = 0; i < N; i++) {
    printf("Particle %d: x = %f, y = %f, z = %f, vx = %f, vy = %f, vz = %f\n", i, x[i], y[i], z[i], vx[i], vy[i], vz[i]);
  }

  return 0;
}