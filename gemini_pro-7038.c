//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass, radius, and gravitational constant
#define MASS 1.0
#define RADIUS 1.0
#define G 6.674e-11

// Define the time step
#define DT 0.01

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
} particle;

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    particles[i].x = (double)rand() / (double)RAND_MAX * 2.0 * RADIUS - RADIUS;
    particles[i].y = (double)rand() / (double)RAND_MAX * 2.0 * RADIUS - RADIUS;
    particles[i].z = (double)rand() / (double)RAND_MAX * 2.0 * RADIUS - RADIUS;
    particles[i].vx = 0.0;
    particles[i].vy = 0.0;
    particles[i].vz = 0.0;
  }
}

// Calculate the gravitational force between two particles
void calculate_force(particle *particle1, particle *particle2) {
  double dx = particle2->x - particle1->x;
  double dy = particle2->y - particle1->y;
  double dz = particle2->z - particle1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double f = G * MASS * MASS / (r * r);
  particle1->vx += f * dx / r;
  particle1->vy += f * dy / r;
  particle1->vz += f * dz / r;
}

// Update the positions and velocities of the particles
void update_particles() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calculate_force(&particles[i], &particles[j]);
    }
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Print the positions of the particles
void print_particles() {
  for (int i = 0; i < N; i++) {
    printf("%lf %lf %lf\n", particles[i].x, particles[i].y, particles[i].z);
  }
}

int main() {
  // Initialize the particles
  initialize_particles();

  // Update the particles for a number of time steps
  for (int i = 0; i < 1000; i++) {
    update_particles();
  }

  // Print the positions of the particles
  print_particles();

  return 0;
}