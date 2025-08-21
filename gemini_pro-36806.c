//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass, radius and density of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m
#define EARTH_DENSITY 5515 // kg/m^3

// Define the gravitational constant
#define G 6.67408e-11 // m^3 kg^-1 s^-2

// Define the time step for the simulation
#define DT 1 // s

// Define the number of particles in the simulation
#define N 1000

// Define the particle structure
typedef struct particle {
  double x; // x-coordinate
  double y; // y-coordinate
  double z; // z-coordinate
  double vx; // x-velocity
  double vy; // y-velocity
  double vz; // z-velocity
  double m; // mass
} particle;

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
  for (int i = 0; i < N; i++) {
    // Randomize the particle's position within a sphere of radius 1
    particles[i].x = (2 * ((double)rand() / (double)RAND_MAX) - 1) * EARTH_RADIUS;
    particles[i].y = (2 * ((double)rand() / (double)RAND_MAX) - 1) * EARTH_RADIUS;
    particles[i].z = (2 * ((double)rand() / (double)RAND_MAX) - 1) * EARTH_RADIUS;

    // Randomize the particle's velocity within a range of -10 to 10 m/s
    particles[i].vx = (2 * ((double)rand() / (double)RAND_MAX) - 1) * 10;
    particles[i].vy = (2 * ((double)rand() / (double)RAND_MAX) - 1) * 10;
    particles[i].vz = (2 * ((double)rand() / (double)RAND_MAX) - 1) * 10;

    // Set the particle's mass to 1 kg
    particles[i].m = 1;
  }
}

// Calculate the gravitational force between two particles
void calculate_force(particle *p1, particle *p2) {
  // Calculate the distance between the two particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force between the two particles
  double f = G * p1->m * p2->m / (r * r);

  // Calculate the unit vector pointing from p1 to p2
  double ux = dx / r;
  double uy = dy / r;
  double uz = dz / r;

  // Apply the force to p1
  p1->vx += f * ux * DT;
  p1->vy += f * uy * DT;
  p1->vz += f * uz * DT;

  // Apply the negative force to p2
  p2->vx -= f * ux * DT;
  p2->vy -= f * uy * DT;
  p2->vz -= f * uz * DT;
}

// Update the positions and velocities of the particles
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Update the particle's position
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;

    // Calculate the force on the particle from all other particles
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calculate_force(&particles[i], &particles[j]);
      }
    }

    // Update the particle's velocity
    particles[i].vx += particles[i].vx * DT;
    particles[i].vy += particles[i].vy * DT;
    particles[i].vz += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  initialize_particles();

  // Simulate the physics for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the particles
    update_particles();
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}