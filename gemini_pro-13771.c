//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11 // m^3 kg^-1 s^-2

// Define the mass of the Earth
#define M_EARTH 5.972e24 // kg

// Define the radius of the Earth
#define R_EARTH 6.371e6 // m

// Define the time step
#define DT 1.0 // s

// Define the number of particles
#define N 100

// Define the particle data structure
typedef struct {
  double m; // mass (kg)
  double x; // position (m)
  double y; // position (m)
  double z; // position (m)
  double vx; // velocity (m/s)
  double vy; // velocity (m/s)
  double vz; // velocity (m/s)
} particle;

// Initialize the particles
void init_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Set the mass of the particle
    particles[i].m = 1.0; // kg

    // Set the initial position of the particle
    particles[i].x = (drand48() - 0.5) * 2 * R_EARTH; // m
    particles[i].y = (drand48() - 0.5) * 2 * R_EARTH; // m
    particles[i].z = (drand48() - 0.5) * 2 * R_EARTH; // m

    // Set the initial velocity of the particle
    particles[i].vx = (drand48() - 0.5) * 100; // m/s
    particles[i].vy = (drand48() - 0.5) * 100; // m/s
    particles[i].vz = (drand48() - 0.5) * 100; // m/s
  }
}

// Update the particles
void update_particles(particle *particles) {
  // Calculate the gravitational force between the particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      // Calculate the distance between the particles
      double dx = particles[j].x - particles[i].x;
      double dy = particles[j].y - particles[i].y;
      double dz = particles[j].z - particles[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force between the particles
      double f = G * particles[i].m * particles[j].m / (r * r);

      // Calculate the acceleration of the particles
      double ax = f * dx / r;
      double ay = f * dy / r;
      double az = f * dz / r;

      // Update the velocity of the particles
      particles[i].vx += ax * DT;
      particles[i].vy += ay * DT;
      particles[i].vz += az * DT;

      // Update the position of the particles
      particles[i].x += particles[i].vx * DT;
      particles[i].y += particles[i].vy * DT;
      particles[i].z += particles[i].vz * DT;
    }
  }
}

// Main function
int main() {
  // Initialize the particles
  particle particles[N];
  init_particles(particles);

  // Update the particles
  for (int i = 0; i < 1000; i++) {
    update_particles(particles);
  }

  // Print the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}