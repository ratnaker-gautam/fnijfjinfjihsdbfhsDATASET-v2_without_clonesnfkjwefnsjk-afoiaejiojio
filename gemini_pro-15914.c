//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
const double G = 6.674e-11;

// Define the mass of the earth in kg
const double EARTH_MASS = 5.972e24;

// Define the radius of the earth in meters
const double EARTH_RADIUS = 6.371e6;

// Define the time step in seconds
const double DT = 1.0;

// Define the number of particles
const int N = 100;

// Define the structure of a particle
typedef struct {
  double x; // The x-coordinate of the particle in meters
  double y; // The y-coordinate of the particle in meters
  double z; // The z-coordinate of the particle in meters
  double vx; // The x-velocity of the particle in meters per second
  double vy; // The y-velocity of the particle in meters per second
  double vz; // The z-velocity of the particle in meters per second
  double m; // The mass of the particle in kilograms
} particle;

// Initialize the particles
void initialize_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Randomly generate the position of the particle
    particles[i].x = (rand() / (RAND_MAX / (2 * EARTH_RADIUS))) - EARTH_RADIUS;
    particles[i].y = (rand() / (RAND_MAX / (2 * EARTH_RADIUS))) - EARTH_RADIUS;
    particles[i].z = (rand() / (RAND_MAX / (2 * EARTH_RADIUS))) - EARTH_RADIUS;

    // Randomly generate the velocity of the particle
    particles[i].vx = (rand() / (RAND_MAX / (200))) - 100;
    particles[i].vy = (rand() / (RAND_MAX / (200))) - 100;
    particles[i].vz = (rand() / (RAND_MAX / (200))) - 100;

    // Randomly generate the mass of the particle
    particles[i].m = (rand() / (RAND_MAX / (1000))) + 1;
  }
}

// Update the positions and velocities of the particles
void update_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Calculate the net force on the particle
    double Fx = 0.0;
    double Fy = 0.0;
    double Fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        // Calculate the distance between the two particles
        double dx = particles[i].x - particles[j].x;
        double dy = particles[i].y - particles[j].y;
        double dz = particles[i].z - particles[j].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);

        // Calculate the force between the two particles
        double f = G * particles[i].m * particles[j].m / (r * r);

        // Add the force to the net force
        Fx += f * dx / r;
        Fy += f * dy / r;
        Fz += f * dz / r;
      }
    }

    // Update the position of the particle
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;

    // Update the velocity of the particle
    particles[i].vx += Fx / particles[i].m * DT;
    particles[i].vy += Fy / particles[i].m * DT;
    particles[i].vz += Fz / particles[i].m * DT;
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
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}