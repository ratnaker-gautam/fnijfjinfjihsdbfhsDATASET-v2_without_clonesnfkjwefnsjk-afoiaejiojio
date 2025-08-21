//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: imaginative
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
#define DT 10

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
  double m;
} particle;

// Create an array of particles
particle particles[N];

// Initialize the particles
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Set the position of the particle
    particles[i].x = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    particles[i].y = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    particles[i].z = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;

    // Set the velocity of the particle
    particles[i].vx = (double)rand() / RAND_MAX * 100;
    particles[i].vy = (double)rand() / RAND_MAX * 100;
    particles[i].vz = (double)rand() / RAND_MAX * 100;

    // Set the mass of the particle
    particles[i].m = (double)rand() / RAND_MAX * 1000;
  }
}

// Calculate the gravitational force between two particles
void calc_force(particle *p1, particle *p2) {
  // Calculate the distance between the particles
  double dx = p1->x - p2->x;
  double dy = p1->y - p2->y;
  double dz = p1->z - p2->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the force between the particles
  double force = G * p1->m * p2->m / (r * r);

  // Calculate the direction of the force
  double fx = force * dx / r;
  double fy = force * dy / r;
  double fz = force * dz / r;

  // Apply the force to the particles
  p1->vx += fx / p1->m * DT;
  p1->vy += fy / p1->m * DT;
  p1->vz += fz / p1->m * DT;
  p2->vx -= fx / p2->m * DT;
  p2->vy -= fy / p2->m * DT;
  p2->vz -= fz / p2->m * DT;
}

// Update the positions of the particles
void update_particles() {
  for (int i = 0; i < N; i++) {
    // Calculate the force on the particle
    for (int j = 0; j < N; j++) {
      if (i != j) {
        calc_force(&particles[i], &particles[j]);
      }
    }

    // Update the position of the particle
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  init_particles();

  // Run the simulation
  for (int i = 0; i < 10000; i++) {
    // Update the positions of the particles
    update_particles();

    // Print the positions of the particles
    for (int j = 0; j < N; j++) {
      printf("%f %f %f\n", particles[j].x, particles[j].y, particles[j].z);
    }

    printf("\n");
  }

  return 0;
}