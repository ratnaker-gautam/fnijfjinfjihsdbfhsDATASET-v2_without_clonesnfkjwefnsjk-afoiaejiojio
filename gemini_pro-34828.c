//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: expert-level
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
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
} particle_t;

// Define the particle array
particle_t particles[N];

// Initialize the particles
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    particles[i].x = (rand() / (double)RAND_MAX) * 2.0 * R_EARTH - R_EARTH;
    particles[i].y = (rand() / (double)RAND_MAX) * 2.0 * R_EARTH - R_EARTH;
    particles[i].z = (rand() / (double)RAND_MAX) * 2.0 * R_EARTH - R_EARTH;
    particles[i].vx = (rand() / (double)RAND_MAX) * 2000.0 - 1000.0;
    particles[i].vy = (rand() / (double)RAND_MAX) * 2000.0 - 1000.0;
    particles[i].vz = (rand() / (double)RAND_MAX) * 2000.0 - 1000.0;
    particles[i].m = (rand() / (double)RAND_MAX) * 1000.0 + 100.0;
  }
}

// Update the particles
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Calculate the force on the particle
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i == j) {
        continue;
      }
      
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

  // Update the particles
  for (int i = 0; i < 10000; i++) {
    update_particles();
  }

  // Print the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}