//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass, charge, and position of the electron
#define MASS 9.1093837015e-31 // kg
#define CHARGE -1.602176634e-19 // C
#define X0 0.0 // m
#define Y0 0.0 // m

// Define the time step
#define DT 0.001 // s

// Define the electric field
#define EX 0.0 // V/m
#define EY 100000.0 // V/m

// Define the magnetic field
#define BX 0.0 // T
#define BY 0.0 // T

// Define the gravitational field
#define GX 0.0 // m/s^2
#define GY -9.81 // m/s^2

// Define the restitution coefficient
#define R 0.9

// Calculate the force on the electron
void calculateForce(double *fx, double *fy, double x, double y, double vx, double vy) {
  // Electric force
  *fx += CHARGE * EX;
  *fy += CHARGE * EY;

  // Magnetic force
  *fx += CHARGE * vy * BX;
  *fy -= CHARGE * vx * BX;

  // Gravitational force
  *fx += MASS * GX;
  *fy += MASS * GY;
}

// Update the position of the electron
void updatePosition(double *x, double *y, double vx, double vy) {
  // Update the position
  *x += vx * DT;
  *y += vy * DT;
}

// Update the velocity of the electron
void updateVelocity(double *vx, double *vy, double fx, double fy) {
  // Update the velocity
  *vx += fx * DT / MASS;
  *vy += fy * DT / MASS;
}

// Check for collisions with the walls
void checkCollisions(double *x, double *y, double *vx, double *vy) {
  // Check for collisions with the left wall
  if (*x < 0.0) {
    *x = -*x;
    *vx = -*vx * R;
  }

  // Check for collisions with the right wall
  if (*x > 1.0) {
    *x = 2.0 - *x;
    *vx = -*vx * R;
  }

  // Check for collisions with the top wall
  if (*y < 0.0) {
    *y = -*y;
    *vy = -*vy * R;
  }

  // Check for collisions with the bottom wall
  if (*y > 1.0) {
    *y = 2.0 - *y;
    *vy = -*vy * R;
  }
}

// Main function
int main() {
  // Initialize the electron's position and velocity
  double x = X0;
  double y = Y0;
  double vx = 0.0;
  double vy = 0.0;

  // Main loop
  while (1) {
    // Calculate the force on the electron
    double fx = 0.0;
    double fy = 0.0;
    calculateForce(&fx, &fy, x, y, vx, vy);

    // Update the position of the electron
    updatePosition(&x, &y, vx, vy);

    // Update the velocity of the electron
    updateVelocity(&vx, &vy, fx, fy);

    // Check for collisions with the walls
    checkCollisions(&x, &y, &vx, &vy);

    // Print the electron's position and velocity
    printf("x = %f, y = %f, vx = %f, vy = %f\n", x, y, vx, vy);
  }

  return 0;
}