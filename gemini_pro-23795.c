//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: visionary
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
  double m;
} Particle;

// Initialize the particles
void init_particles(Particle *particles) {
  for (int i = 0; i < N; i++) {
    particles[i].x = (rand() / (double)RAND_MAX - 0.5) * EARTH_RADIUS;
    particles[i].y = (rand() / (double)RAND_MAX - 0.5) * EARTH_RADIUS;
    particles[i].z = (rand() / (double)RAND_MAX - 0.5) * EARTH_RADIUS;
    particles[i].vx = (rand() / (double)RAND_MAX - 0.5) * 100;
    particles[i].vy = (rand() / (double)RAND_MAX - 0.5) * 100;
    particles[i].vz = (rand() / (double)RAND_MAX - 0.5) * 100;
    particles[i].m = 1000;
  }
}

// Calculate the force between two particles
void calc_force(Particle *particle1, Particle *particle2, double *fx, double *fy, double *fz) {
  double dx = particle2->x - particle1->x;
  double dy = particle2->y - particle1->y;
  double dz = particle2->z - particle1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  *fx = G * particle1->m * particle2->m * dx / (r * r * r);
  *fy = G * particle1->m * particle2->m * dy / (r * r * r);
  *fz = G * particle1->m * particle2->m * dz / (r * r * r);
}

// Update the velocities and positions of the particles
void update_particles(Particle *particles) {
  for (int i = 0; i < N; i++) {
    double fx = 0;
    double fy = 0;
    double fz = 0;
    for (int j = 0; j < N; j++) {
      if (i == j) {
        continue;
      }
      calc_force(&particles[i], &particles[j], &fx, &fy, &fz);
      particles[i].vx += fx * DT / particles[i].m;
      particles[i].vy += fy * DT / particles[i].m;
      particles[i].vz += fz * DT / particles[i].m;
    }
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  Particle particles[N];
  init_particles(particles);

  // Simulate the physics
  for (int i = 0; i < 10000; i++) {
    update_particles(particles);
  }

  // Print the final positions of the particles
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}