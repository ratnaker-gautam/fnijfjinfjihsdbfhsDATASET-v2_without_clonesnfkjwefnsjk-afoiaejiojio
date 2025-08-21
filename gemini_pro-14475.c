//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: rigorous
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

// Define the structure of a particle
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
void init_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius R_EARTH
    p[i].x = (2.0 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;
    p[i].y = (2.0 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;
    p[i].z = (2.0 * R_EARTH * ((double)rand() / (double)RAND_MAX)) - R_EARTH;

    // Generate a random velocity within a range of -100 m/s to 100 m/s
    p[i].vx = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;
    p[i].vy = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;
    p[i].vz = (200.0 * ((double)rand() / (double)RAND_MAX)) - 100.0;

    // Generate a random mass within a range of 1 kg to 100 kg
    p[i].m = (99.0 * ((double)rand() / (double)RAND_MAX)) + 1.0;
  }
}

// Calculate the gravitational force between two particles
void calc_force(particle *p1, particle *p2, double *fx, double *fy, double *fz) {
  // Calculate the distance between the particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * p1->m * p2->m / (r * r);

  // Calculate the force components
  *fx = f * dx / r;
  *fy = f * dy / r;
  *fz = f * dz / r;
}

// Update the velocities and positions of the particles
void update_particles(particle *p) {
  // Calculate the forces on each particle
  for (int i = 0; i < N; i++) {
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calc_force(&p[i], &p[j], &fx, &fy, &fz);
      }
    }

    // Calculate the acceleration of the particle
    p[i].vx += fx / p[i].m * DT;
    p[i].vy += fy / p[i].m * DT;
    p[i].vz += fz / p[i].m * DT;

    // Calculate the position of the particle
    p[i].x += p[i].vx * DT;
    p[i].y += p[i].vy * DT;
    p[i].z += p[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  particle p[N];
  init_particles(p);

  // Run the simulation
  for (int t = 0; t < 1000; t++) {
    // Update the velocities and positions of the particles
    update_particles(p);

    // Print the positions of the particles
    for (int i = 0; i < N; i++) {
      printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }
  }

  return 0;
}