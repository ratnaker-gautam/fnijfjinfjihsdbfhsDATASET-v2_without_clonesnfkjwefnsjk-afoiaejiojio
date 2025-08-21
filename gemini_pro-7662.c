//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: thoughtful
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

// Define the particle structure
typedef struct {
  double m; // mass
  double r[3]; // position
  double v[3]; // velocity
} particle_t;

// Create an array of particles
particle_t particles[N];

// Initialize the particles
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Set the mass of the particle
    particles[i].m = 1.0;

    // Set the position of the particle
    particles[i].r[0] = (double)(rand() % (int)(2 * R_EARTH)) - R_EARTH;
    particles[i].r[1] = (double)(rand() % (int)(2 * R_EARTH)) - R_EARTH;
    particles[i].r[2] = (double)(rand() % (int)(2 * R_EARTH)) - R_EARTH;

    // Set the velocity of the particle
    particles[i].v[0] = (double)(rand() % 100) / 100.0;
    particles[i].v[1] = (double)(rand() % 100) / 100.0;
    particles[i].v[2] = (double)(rand() % 100) / 100.0;
  }
}

// Update the positions of the particles
void update_positions() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration of the particle
    double a[3] = {0.0, 0.0, 0.0};
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = particles[j].r[0] - particles[i].r[0];
      double dy = particles[j].r[1] - particles[i].r[1];
      double dz = particles[j].r[2] - particles[i].r[2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * particles[i].m * particles[j].m / (r * r);
      a[0] += f * dx / r;
      a[1] += f * dy / r;
      a[2] += f * dz / r;
    }

    // Update the position of the particle
    particles[i].r[0] += particles[i].v[0] * DT + 0.5 * a[0] * DT * DT;
    particles[i].r[1] += particles[i].v[1] * DT + 0.5 * a[1] * DT * DT;
    particles[i].r[2] += particles[i].v[2] * DT + 0.5 * a[2] * DT * DT;
  }
}

// Update the velocities of the particles
void update_velocities() {
  for (int i = 0; i < N; i++) {
    // Calculate the acceleration of the particle
    double a[3] = {0.0, 0.0, 0.0};
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = particles[j].r[0] - particles[i].r[0];
      double dy = particles[j].r[1] - particles[i].r[1];
      double dz = particles[j].r[2] - particles[i].r[2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * particles[i].m * particles[j].m / (r * r);
      a[0] += f * dx / r;
      a[1] += f * dy / r;
      a[2] += f * dz / r;
    }

    // Update the velocity of the particle
    particles[i].v[0] += 0.5 * (a[0] + a[0]) * DT;
    particles[i].v[1] += 0.5 * (a[1] + a[1]) * DT;
    particles[i].v[2] += 0.5 * (a[2] + a[2]) * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  init_particles();

  // Run the simulation
  for (int i = 0; i < 1000; i++) {
    // Update the positions of the particles
    update_positions();

    // Update the velocities of the particles
    update_velocities();
  }

  // Print the positions of the particles
  for (int i = 0; i < N; i++) {
    printf("Particle %d: %.2f %.2f %.2f\n", i, particles[i].r[0], particles[i].r[1], particles[i].r[2]);
  }

  return 0;
}