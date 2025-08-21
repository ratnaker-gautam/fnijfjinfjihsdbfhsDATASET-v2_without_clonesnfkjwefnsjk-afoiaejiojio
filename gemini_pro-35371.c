//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the physical constants
#define MASS 1.0
#define CHARGE 1.0
#define SPRING_CONSTANT 1.0
#define GRAVITY 9.81

// Define the simulation parameters
#define DT 0.01
#define NUM_STEPS 1000

// Define the particle struct
typedef struct {
  double x;
  double y;
  double vx;
  double vy;
  double mass;
  double charge;
} particle;

// Initialize the particles
particle particles[2];

int main() {
  // Initialize the particles
  particles[0].x = 0.0;
  particles[0].y = 0.0;
  particles[0].vx = 0.0;
  particles[0].vy = 0.0;
  particles[0].mass = MASS;
  particles[0].charge = CHARGE;

  particles[1].x = 1.0;
  particles[1].y = 0.0;
  particles[1].vx = 0.0;
  particles[1].vy = 0.0;
  particles[1].mass = MASS;
  particles[1].charge = CHARGE;

  // Simulate the particles
  for (int i = 0; i < NUM_STEPS; i++) {
    // Calculate the forces on the particles
    double fx1 = -SPRING_CONSTANT * (particles[0].x - particles[1].x);
    double fy1 = -GRAVITY * particles[0].mass;
    double fx2 = -SPRING_CONSTANT * (particles[1].x - particles[0].x);
    double fy2 = -GRAVITY * particles[1].mass;

    // Update the positions and velocities of the particles
    particles[0].x += particles[0].vx * DT;
    particles[0].y += particles[0].vy * DT;
    particles[0].vx += fx1 / particles[0].mass * DT;
    particles[0].vy += fy1 / particles[0].mass * DT;

    particles[1].x += particles[1].vx * DT;
    particles[1].y += particles[1].vy * DT;
    particles[1].vx += fx2 / particles[1].mass * DT;
    particles[1].vy += fy2 / particles[1].mass * DT;

    // Print the positions of the particles
    printf("%f %f\n", particles[0].x, particles[0].y);
    printf("%f %f\n", particles[1].x, particles[1].y);
  }

  return 0;
}