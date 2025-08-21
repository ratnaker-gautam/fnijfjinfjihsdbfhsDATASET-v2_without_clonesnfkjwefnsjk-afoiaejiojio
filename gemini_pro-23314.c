//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define EARTH_MASS 5.972e24

// Define the radius of the Earth.
#define EARTH_RADIUS 6.371e6

// Define the time step.
#define DT 1.0

// Define the number of particles.
#define N 1000

// Define the particle structure.
typedef struct {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double mass;
} Particle;

// Create an array of particles.
Particle particles[N];

// Initialize the particles.
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Set the particle's position.
    particles[i].x = EARTH_RADIUS * (2.0 * rand() / RAND_MAX - 1.0);
    particles[i].y = EARTH_RADIUS * (2.0 * rand() / RAND_MAX - 1.0);
    particles[i].z = EARTH_RADIUS * (2.0 * rand() / RAND_MAX - 1.0);

    // Set the particle's velocity.
    particles[i].vx = 0.0;
    particles[i].vy = 0.0;
    particles[i].vz = 0.0;

    // Set the particle's mass.
    particles[i].mass = 1.0;
  }
}

// Update the particles' positions and velocities.
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Update the particle's position.
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;

    // Update the particle's velocity.
    for (int j = 0; j < N; j++) {
      if (i == j) {
        continue;
      }

      // Calculate the distance between the two particles.
      double dx = particles[i].x - particles[j].x;
      double dy = particles[i].y - particles[j].y;
      double dz = particles[i].z - particles[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the force between the two particles.
      double f = G * particles[i].mass * particles[j].mass / (r * r);

      // Calculate the acceleration due to the force.
      double ax = f * dx / r;
      double ay = f * dy / r;
      double az = f * dz / r;

      // Update the particle's velocity.
      particles[i].vx += ax * DT;
      particles[i].vy += ay * DT;
      particles[i].vz += az * DT;
    }
  }
}

// Main function.
int main() {
  // Initialize the particles.
  init_particles();

  // Update the particles' positions and velocities.
  for (int i = 0; i < 10000; i++) {
    update_particles();
  }

  // Print the particles' positions and velocities.
  for (int i = 0; i < N; i++) {
    printf("%f %f %f %f %f %f\n", particles[i].x, particles[i].y, particles[i].z, particles[i].vx, particles[i].vy, particles[i].vz);
  }

  return 0;
}