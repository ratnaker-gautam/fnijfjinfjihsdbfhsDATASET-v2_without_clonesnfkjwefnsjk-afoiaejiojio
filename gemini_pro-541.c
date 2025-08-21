//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: imaginative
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

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    // Randomize the particle's position
    particles[i].x = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    particles[i].y = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    particles[i].z = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;

    // Randomize the particle's velocity
    particles[i].vx = (double)rand() / RAND_MAX * 2000 - 1000;
    particles[i].vy = (double)rand() / RAND_MAX * 2000 - 1000;
    particles[i].vz = (double)rand() / RAND_MAX * 2000 - 1000;

    // Set the particle's mass
    particles[i].m = 1e3;
  }
}

// Update the particles' positions and velocities
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Calculate the gravitational force on the particle
    double fx = 0;
    double fy = 0;
    double fz = 0;
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = particles[j].x - particles[i].x;
      double dy = particles[j].y - particles[i].y;
      double dz = particles[j].z - particles[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      fx += G * particles[i].m * particles[j].m * dx / (r * r * r);
      fy += G * particles[i].m * particles[j].m * dy / (r * r * r);
      fz += G * particles[i].m * particles[j].m * dz / (r * r * r);
    }

    // Update the particle's velocity
    particles[i].vx += fx * DT / particles[i].m;
    particles[i].vy += fy * DT / particles[i].m;
    particles[i].vz += fz * DT / particles[i].m;

    // Update the particle's position
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize_particles();

  // Run the simulation
  for (int i = 0; i < 10000; i++) {
    // Update the particles' positions and velocities
    update_particles();

    // Print the particles' positions
    for (int j = 0; j < N; j++) {
      printf("%f %f %f\n", particles[j].x, particles[j].y, particles[j].z);
    }
    printf("\n\n");
  }

  return 0;
}