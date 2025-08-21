//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Particle data structure
typedef struct Particle {
  double x;  // Position
  double y;  // Position
  double vx;  // Velocity
  double vy;  // Velocity
  double m;  // Mass
} Particle;

// Simulation parameters
const int N = 100;  // Number of particles
const double G = 6.674e-11;  // Gravitational constant
const double dt = 1e-4;  // Time step
const double radius = 1e2;  // Size of the simulation box

// Initialize the particles
void init_particles(Particle *particles) {
  for (int i = 0; i < N; i++) {
    // Generate random positions and velocities
    particles[i].x = (double)rand() / RAND_MAX * radius;
    particles[i].y = (double)rand() / RAND_MAX * radius;
    particles[i].vx = (double)rand() / RAND_MAX * 100;
    particles[i].vy = (double)rand() / RAND_MAX * 100;
    // Assign random mass between 1kg to 10kg
    particles[i].m = (double)rand() / RAND_MAX * 9.0 + 1.0;
  }
}

// Calculate the force between two particles
void calculate_force(Particle *particle1, Particle *particle2, double *fx, double *fy) {
  // Calculate the distance between the particles
  double dx = particle2->x - particle1->x;
  double dy = particle2->y - particle1->y;
  double r = sqrt(dx * dx + dy * dy);
  // Calculate the force
  *fx = G * particle1->m * particle2->m * dx / (r * r * r);
  *fy = G * particle1->m * particle2->m * dy / (r * r * r);
}

// Update the state of the particles
void update_particles(Particle *particles) {
  // Calculate the force on each particle
  for (int i = 0; i < N; i++) {
    double fx = 0.0;
    double fy = 0.0;
    for (int j = 0; j < N; j++) {
      if (i != j) {
        double fxi, fyi;
        calculate_force(&particles[i], &particles[j], &fxi, &fyi);
        fx += fxi;
        fy += fyi;
      }
    }
    // Update the acceleration
    particles[i].vx += fx / particles[i].m * dt;
    particles[i].vy += fy / particles[i].m * dt;
    // Update the position
    particles[i].x += particles[i].vx * dt;
    particles[i].y += particles[i].vy * dt;
  }
}

// Visualize the particles
void visualize_particles(Particle *particles) {
  // Clear the screen
  printf("\033[2J");
  // Draw the particles
  for (int i = 0; i < N; i++) {
    printf("\033[%d;%dfX", (int)(particles[i].x / radius * 50) + 1, (int)(particles[i].y / radius * 50) + 1);
  }
  // Refresh the screen
  fflush(stdout);
}

int main() {
  // Initialize the particles
  Particle particles[N];
  init_particles(particles);
  // Enter the simulation loop
  while (1) {
    // Update the state of the particles
    update_particles(particles);
    // Visualize the particles
    visualize_particles(particles);
  }
  return 0;
}