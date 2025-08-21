//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: complete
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
#define DT 0.01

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
  double mass;
} particle;

// Initialize the particles
void init_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Generate random positions within a sphere of radius 100000
    particles[i].x = (200000.0 * (double)rand() / (double)RAND_MAX) - 100000.0;
    particles[i].y = (200000.0 * (double)rand() / (double)RAND_MAX) - 100000.0;
    particles[i].z = (200000.0 * (double)rand() / (double)RAND_MAX) - 100000.0;

    // Generate random velocities
    particles[i].vx = (200.0 * (double)rand() / (double)RAND_MAX) - 100.0;
    particles[i].vy = (200.0 * (double)rand() / (double)RAND_MAX) - 100.0;
    particles[i].vz = (200.0 * (double)rand() / (double)RAND_MAX) - 100.0;

    // Set the mass of each particle to 1
    particles[i].mass = 1.0;
  }
}

// Update the positions and velocities of the particles
void update_particles(particle *particles) {
  // Calculate the force on each particle
  for (int i = 0; i < N; i++) {
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i == j) continue;

      // Calculate the distance between the two particles
      double dx = particles[i].x - particles[j].x;
      double dy = particles[i].y - particles[j].y;
      double dz = particles[i].z - particles[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the force between the two particles
      double f = G * particles[i].mass * particles[j].mass / (r * r);

      // Add the force to the force accumulator
      fx += f * dx / r;
      fy += f * dy / r;
      fz += f * dz / r;
    }

    // Update the velocity of the particle
    particles[i].vx += fx * DT / particles[i].mass;
    particles[i].vy += fy * DT / particles[i].mass;
    particles[i].vz += fz * DT / particles[i].mass;

    // Update the position of the particle
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  particle particles[N];
  init_particles(particles);

  // Update the particles for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_particles(particles);
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}