//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: surprised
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
typedef struct particle {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
} particle_t;

// Create an array of particles
particle_t particles[N];

// Initialize the particles
void init_particles() {
  for (int i = 0; i < N; i++) {
    // Generate a random position within a sphere of radius 1000 km
    particles[i].x = (rand() % 2000 - 1000) * 1000;
    particles[i].y = (rand() % 2000 - 1000) * 1000;
    particles[i].z = (rand() % 2000 - 1000) * 1000;

    // Generate a random velocity within a range of -100 to 100 m/s
    particles[i].vx = (rand() % 200 - 100) * 100;
    particles[i].vy = (rand() % 200 - 100) * 100;
    particles[i].vz = (rand() % 200 - 100) * 100;

    // Generate a random mass within a range of 1 to 100 kg
    particles[i].m = (rand() % 100 + 1) * 1000;
  }
}

void print_particles(FILE *f) {
    for (int i = 0; i < N; i++) {
      fprintf(f, "%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

// Calculate the gravitational force between two particles
void calc_gravity(particle_t *p1, particle_t *p2) {
  // Calculate the distance between the particles
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  
  // Calculate the gravitational force
  double f = G * p1->m * p2->m / (r * r);

  // Calculate the unit vector pointing from p1 to p2
  double ux = dx / r;
  double uy = dy / r;
  double uz = dz / r;

  // Apply the force to p1
  p1->vx += f * ux * DT / p1->m;
  p1->vy += f * uy * DT / p1->m;
  p1->vz += f * uz * DT / p1->m;

  // Apply the force to p2
  p2->vx -= f * ux * DT / p2->m;
  p2->vy -= f * uy * DT / p2->m;
  p2->vz -= f * uz * DT / p2->m;
}

// Update the positions and velocities of the particles
void update_particles() {
  // Calculate the gravitational force between each pair of particles
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calc_gravity(&particles[i], &particles[j]);
    }
  }

  // Update the positions and velocities of the particles
  for (int i = 0; i < N; i++) {
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

// Main function
int main() {
  // Initialize the particles
  init_particles();
  FILE *f=fopen("abc.txt","w");
  // Update the particles for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the particles
    update_particles();
    
    // Print the positions of the particles
    print_particles(f);
  }
  
  fclose(f);
  return 0;
}