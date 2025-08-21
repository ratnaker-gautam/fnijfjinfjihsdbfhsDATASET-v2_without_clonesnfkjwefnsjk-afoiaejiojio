//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the planet
#define M 5.972e24

// Define the orbital radius of the planet
#define R 6.371e12

// Define the time step
#define DT 0.01

// Define the mass of the particle
#define mp 1e-3

// Define the initial position and velocity of the particle
#define x0 1e10
#define y0 0
#define z0 0
#define v0x 0
#define v0y 0
#define v0z 0

// Calculate the acceleration of the particle due to gravity
double ax_g(double t) {
  return G * M * mp / R * t * t;
}

// Calculate the position of the particle
double x(double t) {
  return x0 + v0x * t + ax_g(t) * t * t / 2;
}

// Calculate the position of the particle
double y(double t) {
  return y0 + v0y * t + ax_g(t) * t * t / 2;
}

// Calculate the position of the particle
double z(double t) {
  return z0 + v0z * t + ax_g(t) * t * t / 2;
}

// Calculate the velocity of the particle
double v_x(double t) {
  return v0x + ax_g(t) * t;
}

// Calculate the velocity of the particle
double v_y(double t) {
  return v0y;
}

// Calculate the velocity of the particle
double v_z(double t) {
  return v0z;
}

int main() {
  // Initialize the time
  double t = 0;

  // Calculate the position and velocity of the particle over time
  while (t < 10) {
    // Calculate the acceleration of the particle
    double ax_g_t = ax_g(t);

    // Calculate the position of the particle
    double x_t = x(t);
    double y_t = y(t);
    double z_t = z(t);

    // Calculate the velocity of the particle
    double v_x_t = v_x(t);
    double v_y_t = v_y(t);
    double v_z_t = v_z(t);

    // Print the position and velocity of the particle
    printf("Time: %.2lf\n", t);
    printf("Position: (%.2lf, %.2lf, %.2lf)\n", x_t, y_t, z_t);
    printf("Velocity: (%.2lf, %.2lf, %.2lf)\n", v_x_t, v_y_t, v_z_t);

    // Increment the time
    t += DT;
  }

  return 0;
}