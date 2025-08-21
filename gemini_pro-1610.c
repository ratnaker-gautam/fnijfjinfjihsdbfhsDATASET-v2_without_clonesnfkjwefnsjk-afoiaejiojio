//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: calm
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
#define DT 100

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
void initialize_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius 1000 km
    particles[i].x = (2000.0 * (rand() / (RAND_MAX + 1.0))) - 1000.0;
    particles[i].y = (2000.0 * (rand() / (RAND_MAX + 1.0))) - 1000.0;
    particles[i].z = (2000.0 * (rand() / (RAND_MAX + 1.0))) - 1000.0;

    // Generate a random velocity within a range of -100 km/s to 100 km/s
    particles[i].vx = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;
    particles[i].vy = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;
    particles[i].vz = (200.0 * (rand() / (RAND_MAX + 1.0))) - 100.0;

    // Set the mass of the particle to 1 kg
    particles[i].mass = 1.0;
  }
}

// Update the positions and velocities of the particles
void update_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Calculate the force on the particle due to gravity
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        // Calculate the distance between the two particles
        double dx = particles[i].x - particles[j].x;
        double dy = particles[i].y - particles[j].y;
        double dz = particles[i].z - particles[j].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);

        // Calculate the force between the two particles
        double f = G * particles[i].mass * particles[j].mass / (r * r);

        // Add the force to the total force on the particle
        fx += f * dx / r;
        fy += f * dy / r;
        fz += f * dz / r;
      }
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
  initialize_particles(particles);

  // Update the particles for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_particles(particles);
  }

  // Print the positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}