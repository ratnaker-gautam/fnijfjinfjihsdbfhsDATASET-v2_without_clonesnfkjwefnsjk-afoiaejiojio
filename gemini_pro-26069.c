//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M 5.972e24

// Define the radius of the Earth
#define R 6.378e6

// Define the time step
#define DT 100

// Define the number of particles
#define N 1000

// Define the particle structure
typedef struct {
  double m; // mass
  double x; // x-position
  double y; // y-position
  double z; // z-position
  double vx; // x-velocity
  double vy; // y-velocity
  double vz; // z-velocity
} particle;

// Initialize the particles
void init_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Generate random mass between 1 and 100
    p[i].m = (double)rand() / RAND_MAX * 100 + 1;
    // Generate random position within the Earth's radius
    p[i].x = (double)rand() / RAND_MAX * R - R / 2;
    p[i].y = (double)rand() / RAND_MAX * R - R / 2;
    p[i].z = (double)rand() / RAND_MAX * R - R / 2;
    // Generate random velocity between -100 and 100
    p[i].vx = (double)rand() / RAND_MAX * 200 - 100;
    p[i].vy = (double)rand() / RAND_MAX * 200 - 100;
    p[i].vz = (double)rand() / RAND_MAX * 200 - 100;
  }
}

// Calculate the force between two particles
void calc_force(particle *p1, particle *p2, double *fx, double *fy, double *fz) {
  // Calculate the distance between the two particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  // Calculate the force between the two particles
  *fx = G * p1->m * p2->m * dx / (r * r * r);
  *fy = G * p1->m * p2->m * dy / (r * r * r);
  *fz = G * p1->m * p2->m * dz / (r * r * r);
}

// Update the position and velocity of the particles
void update_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Calculate the total force on the particle
    double fx = 0, fy = 0, fz = 0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calc_force(&p[i], &p[j], &fx, &fy, &fz);
      }
    }
    // Update the position of the particle
    p[i].x += p[i].vx * DT;
    p[i].y += p[i].vy * DT;
    p[i].z += p[i].vz * DT;
    // Update the velocity of the particle
    p[i].vx += fx / p[i].m * DT;
    p[i].vy += fy / p[i].m * DT;
    p[i].vz += fz / p[i].m * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  particle p[N];
  init_particles(p);
  // Update the particles for a number of time steps
  for (int i = 0; i < 10000; i++) {
    update_particles(p);
  }
  return 0;
}