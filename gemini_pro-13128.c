//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11 // N m^2 / kg^2

// Define the mass of the Earth
#define M 5.972e24 // kg

// Define the radius of the Earth
#define R 6.371e6 // m

// Define the time step
#define DT 1.0 // s

// Define the number of particles
#define N 1000

// Define the random number generator
#define RAND_MAX 2147483647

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
void init_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius R
    p->x = (double)rand() / RAND_MAX * 2 * R - R;
    p->y = (double)rand() / RAND_MAX * 2 * R - R;
    p->z = (double)rand() / RAND_MAX * 2 * R - R;

    // Generate a random velocity within a sphere of radius 100 m/s
    p->vx = (double)rand() / RAND_MAX * 200 - 100;
    p->vy = (double)rand() / RAND_MAX * 200 - 100;
    p->vz = (double)rand() / RAND_MAX * 200 - 100;

    // Set the mass of the particle
    p->m = 1.0; // kg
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
  *fx = G * p1->m * p2->m * dx / (r * r * r);
  *fy = G * p1->m * p2->m * dy / (r * r * r);
  *fz = G * p1->m * p2->m * dz / (r * r * r);
}

// Update the velocities and positions of the particles
void update_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    // Calculate the net force on the particle
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      calc_force(&p[i], &p[j], &fx, &fy, &fz);
    }

    // Update the velocity of the particle
    p->vx += fx / p->m * DT;
    p->vy += fy / p->m * DT;
    p->vz += fz / p->m * DT;

    // Update the position of the particle
    p->x += p->vx * DT;
    p->y += p->vy * DT;
    p->z += p->vz * DT;
  }
}

// Print the positions of the particles
void print_particles(particle *p) {
  for (int i = 0; i < N; i++) {
    printf("%lf %lf %lf\n", p->x, p->y, p->z);
  }
}

// Main function
int main() {
  // Initialize the particles
  particle p[N];
  init_particles(p);

  // Update the particles for 100 time steps
  for (int i = 0; i < 100; i++) {
    update_particles(p);
  }

  // Print the positions of the particles
  print_particles(p);

  return 0;
}