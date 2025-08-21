//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 1.0

// Define the number of particles
#define N 1000

// Define the particle structure
typedef struct {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
} particle;

// Initialize the particles
void initialize_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Set the initial position of the particle
    p[i].x = (2 * (double)rand() / RAND_MAX - 1) * EARTH_RADIUS;
    p[i].y = (2 * (double)rand() / RAND_MAX - 1) * EARTH_RADIUS;
    p[i].z = (2 * (double)rand() / RAND_MAX - 1) * EARTH_RADIUS;

    // Set the initial velocity of the particle
    p[i].vx = (2 * (double)rand() / RAND_MAX - 1) * 100;
    p[i].vy = (2 * (double)rand() / RAND_MAX - 1) * 100;
    p[i].vz = (2 * (double)rand() / RAND_MAX - 1) * 100;

    // Set the mass of the particle
    p[i].m = 1e6;
  }
}

// Update the forces on the particles
void update_forces(particle *p) {
  for (int i = 0; i < N; i++) {
    // Reset the force on the particle
    p[i].vx = 0;
    p[i].vy = 0;
    p[i].vz = 0;

    // Calculate the force on the particle due to gravity
    for (int j = 0; j < N; j++) {
      if (i == j) {
        continue;
      }

      // Calculate the distance between the particles
      double dx = p[i].x - p[j].x;
      double dy = p[i].y - p[j].y;
      double dz = p[i].z - p[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the force between the particles
      double f = G * p[i].m * p[j].m / (r * r);

      // Add the force to the particle
      p[i].vx += f * dx / r;
      p[i].vy += f * dy / r;
      p[i].vz += f * dz / r;
    }
  }
}

// Update the positions of the particles
void update_positions(particle *p) {
  for (int i = 0; i < N; i++) {
    // Update the position of the particle
    p[i].x += p[i].vx * DT;
    p[i].y += p[i].vy * DT;
    p[i].z += p[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  particle p[N];
  initialize_particles(p);

  // Update the forces on the particles
  update_forces(p);

  // Update the positions of the particles
  update_positions(p);

  // Print the positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
  }

  return 0;
}