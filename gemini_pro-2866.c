//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the number of particles
#define N 100

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 0.001

// Define the mass of each particle
#define MASS 1

// Define the initial positions and velocities of the particles
double x[N];
double y[N];
double vx[N];
double vy[N];

// Initialize the positions and velocities of the particles
void init() {
  for (int i = 0; i < N; i++) {
    x[i] = (double)rand() / (double)RAND_MAX;
    y[i] = (double)rand() / (double)RAND_MAX;
    vx[i] = 0.0;
    vy[i] = 0.0;
  }
}

// Calculate the gravitational force between two particles
double force(double x1, double y1, double x2, double y2) {
  double dx = x2 - x1;
  double dy = y2 - y1;
  double r = sqrt(dx * dx + dy * dy);
  return G * MASS * MASS / (r * r);
}

// Calculate the acceleration of a particle
void acceleration(double *ax, double *ay, int i) {
  *ax = 0.0;
  *ay = 0.0;
  for (int j = 0; j < N; j++) {
    if (i != j) {
      double f = force(x[i], y[i], x[j], y[j]);
      double dx = x[j] - x[i];
      double dy = y[j] - y[i];
      *ax += f * dx / sqrt(dx * dx + dy * dy);
      *ay += f * dy / sqrt(dx * dx + dy * dy);
    }
  }
}

// Update the positions and velocities of the particles
void update() {
  for (int i = 0; i < N; i++) {
    double ax, ay;
    acceleration(&ax, &ay, i);
    vx[i] += ax * DT;
    vy[i] += ay * DT;
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
  }
}

// Main loop
int main() {
  init();
  for (int i = 0; i < 10000; i++) {
    update();
  }
  return 0;
}