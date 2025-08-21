//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the object
#define MASS 1.0

// Define the gravitational constant
#define G 9.81

// Define the time step
#define DT 0.01

// Define the initial position and velocity of the object
#define X0 0.0
#define Y0 0.0
#define VX0 0.0
#define VY0 0.0

// Function to calculate the acceleration of the object
void acceleration(double *ax, double *ay, double x, double y, double m) {
  *ax = -G * m * x / pow(x * x + y * y, 1.5);
  *ay = -G * m * y / pow(x * x + y * y, 1.5);
}

// Function to update the position and velocity of the object
void update(double *x, double *y, double *vx, double *vy, double ax, double ay, double dt) {
  *x += *vx * dt + 0.5 * ax * dt * dt;
  *y += *vy * dt + 0.5 * ay * dt * dt;
  *vx += ax * dt;
  *vy += ay * dt;
}

// Function to print the position and velocity of the object
void print(double x, double y, double vx, double vy) {
  printf("x = %f, y = %f, vx = %f, vy = %f\n", x, y, vx, vy);
}

int main() {
  // Initialize the position and velocity of the object
  double x = X0;
  double y = Y0;
  double vx = VX0;
  double vy = VY0;

  // Initialize the acceleration of the object
  double ax, ay;
  acceleration(&ax, &ay, x, y, MASS);

  // Update the position and velocity of the object
  for (int i = 0; i < 1000; i++) {
    update(&x, &y, &vx, &vy, ax, ay, DT);
    acceleration(&ax, &ay, x, y, MASS);
  }

  // Print the position and velocity of the object
  print(x, y, vx, vy);

  return 0;
}