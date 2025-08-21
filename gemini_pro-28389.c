//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the gravitational constant
#define G 6.67408e-11 // m^3 kg^-1 s^-2

// Define the mass of the Earth
#define EARTH_MASS 5.972e24 // kg

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6 // m

// Define the number of particles
#define NUM_PARTICLES 1000

// Define the mass of each particle
#define PARTICLE_MASS 1.0 // kg

// Define the initial velocity of each particle
#define PARTICLE_VELOCITY 10.0 // m/s

// Define the time step
#define DT 0.01 // s

// Define the simulation time
#define T_MAX 100.0 // s

// Create a structure to represent a particle
typedef struct {
  double x; // x-coordinate (m)
  double y; // y-coordinate (m)
  double z; // z-coordinate (m)
  double vx; // x-velocity (m/s)
  double vy; // y-velocity (m/s)
  double vz; // z-velocity (m/s)
  double m; // mass (kg)
} Particle;

// Create an array of particles
Particle particles[NUM_PARTICLES];

// Initialize the particles
void initialize_particles() {
  // Set the initial positions and velocities of the particles
  for (int i = 0; i < NUM_PARTICLES; i++) {
    particles[i].x = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
    particles[i].y = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
    particles[i].z = (rand() / (double)RAND_MAX - 0.5) * 2 * EARTH_RADIUS;
    particles[i].vx = (rand() / (double)RAND_MAX - 0.5) * 2 * PARTICLE_VELOCITY;
    particles[i].vy = (rand() / (double)RAND_MAX - 0.5) * 2 * PARTICLE_VELOCITY;
    particles[i].vz = (rand() / (double)RAND_MAX - 0.5) * 2 * PARTICLE_VELOCITY;
    particles[i].m = PARTICLE_MASS;
  }
}

// Calculate the gravitational force between two particles
void calculate_gravitational_force(Particle *p1, Particle *p2) {
  // Calculate the distance between the particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * p1->m * p2->m / (r * r);

  // Apply the force to the particles
  p1->vx += f * dx / r;
  p1->vy += f * dy / r;
  p1->vz += f * dz / r;
  p2->vx -= f * dx / r;
  p2->vy -= f * dy / r;
  p2->vz -= f * dz / r;
}

// Update the positions and velocities of the particles
void update_particles() {
  // Calculate the gravitational force between all pairs of particles
  for (int i = 0; i < NUM_PARTICLES; i++) {
    for (int j = i + 1; j < NUM_PARTICLES; j++) {
      calculate_gravitational_force(&particles[i], &particles[j]);
    }
  }

  // Update the positions and velocities of the particles
  for (int i = 0; i < NUM_PARTICLES; i++) {
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the particles
  initialize_particles();

  // Run the simulation
  for (double t = 0.0; t < T_MAX; t += DT) {
    // Update the positions and velocities of the particles
    update_particles();

    // Print the positions of the particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
      printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }
  }

  return 0;
}