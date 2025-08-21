//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67e-11

// Define the mass of the Earth
#define M_EARTH 5.97e24

// Define the radius of the Earth
#define R_EARTH 6.37e6

// Define the time step
#define DT 1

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

// Initialize the particles
void init_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius R_EARTH
    particles[i].x = (2 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;
    particles[i].y = (2 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;
    particles[i].z = (2 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;

    // Generate a random velocity within a range of -100 m/s to 100 m/s
    particles[i].vx = (200 * ((double)rand() / (double)RAND_MAX)) - 100;
    particles[i].vy = (200 * ((double)rand() / (double)RAND_MAX)) - 100;
    particles[i].vz = (200 * ((double)rand() / (double)RAND_MAX)) - 100;

    // Set the mass of each particle to 1 kg
    particles[i].m = 1;
  }
}

// Calculate the force between two particles
void calc_force(particle *particle1, particle *particle2, double *fx, double *fy, double *fz) {
  // Calculate the distance between the particles
  double dx = particle2->x - particle1->x;
  double dy = particle2->y - particle1->y;
  double dz = particle2->z - particle1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the force between the particles
  *fx = (G * particle1->m * particle2->m / (r * r)) * dx;
  *fy = (G * particle1->m * particle2->m / (r * r)) * dy;
  *fz = (G * particle1->m * particle2->m / (r * r)) * dz;
}

// Update the velocities and positions of the particles
void update_particles(particle *particles) {
  for (int i = 0; i < N; i++) {
    // Calculate the force on the particle from all other particles
    double fx = 0;
    double fy = 0;
    double fz = 0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calc_force(&particles[i], &particles[j], &fx, &fy, &fz);
      }
    }

    // Update the velocity of the particle
    particles[i].vx += fx / particles[i].m * DT;
    particles[i].vy += fy / particles[i].m * DT;
    particles[i].vz += fz / particles[i].m * DT;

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
  init_particles(particles);

  // Run the simulation for a number of time steps
  for (int t = 0; t < 10000; t++) {
    // Update the velocities and positions of the particles
    update_particles(particles);

    // Print the positions of the particles
    for (int i = 0; i < N; i++) {
      printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }
  }

  return 0;
}