//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define M 5.972e24

// Define the radius of the Earth.
#define R 6.371e6

// Define the time step.
#define DT 1.0

// Define the number of bodies.
#define N 100

// Define the data type for the bodies.
typedef struct {
  double m; // Mass
  double x; // x-coordinate
  double y; // y-coordinate
  double z; // z-coordinate
  double vx; // x-velocity
  double vy; // y-velocity
  double vz; // z-velocity
} body;

// Create an array of bodies.
body bodies[N];

// Initialize the bodies.
void init_bodies() {
  for (int i = 0; i < N; i++) {
    bodies[i].m = 1.0;
    bodies[i].x = (double)rand() / RAND_MAX * 2.0 * R - R;
    bodies[i].y = (double)rand() / RAND_MAX * 2.0 * R - R;
    bodies[i].z = (double)rand() / RAND_MAX * 2.0 * R - R;
    bodies[i].vx = 0.0;
    bodies[i].vy = 0.0;
    bodies[i].vz = 0.0;
  }
}

// Update the positions and velocities of the bodies.
void update_bodies() {
  for (int i = 0; i < N; i++) {
    // Calculate the gravitational force on the body.
    double fx = 0.0;
    double fy = 0.0;
    double fz = 0.0;
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double dz = bodies[j].z - bodies[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * bodies[i].m * bodies[j].m / (r * r);
      fx += f * dx / r;
      fy += f * dy / r;
      fz += f * dz / r;
    }

    // Update the velocity of the body.
    bodies[i].vx += fx * DT / bodies[i].m;
    bodies[i].vy += fy * DT / bodies[i].m;
    bodies[i].vz += fz * DT / bodies[i].m;

    // Update the position of the body.
    bodies[i].x += bodies[i].vx * DT;
    bodies[i].y += bodies[i].vy * DT;
    bodies[i].z += bodies[i].vz * DT;
  }
}

// Print the positions of the bodies.
void print_bodies() {
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
  }
}

// Main function.
int main() {
  // Initialize the bodies.
  init_bodies();

  // Update the positions and velocities of the bodies.
  for (int i = 0; i < 1000; i++) {
    update_bodies();
  }

  // Print the positions of the bodies.
  print_bodies();

  return 0;
}