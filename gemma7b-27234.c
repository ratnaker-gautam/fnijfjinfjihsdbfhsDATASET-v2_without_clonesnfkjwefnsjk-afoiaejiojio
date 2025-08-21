//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Define the mass of each planet
#define M_SUN 1.989e30
#define M_EARTH 5.972e24
#define M_MOON 7.348e22

// Define the position and velocity of each planet
#define X_SUN 0.0
#define Y_SUN 0.0
#define Z_SUN 0.0
#define VX_SUN 0.0
#define VY_SUN 0.0
#define Vz_SUN 0.0

#define X_EARTH 1.518e11
#define Y_EARTH -2.931e11
#define Z_EARTH 0.0
#define VX_EARTH 0.0
#define VY_EARTH 0.0
#define Vz_EARTH 0.0

#define X_MOON 3.844e8
#define Y_MOON -2.931e11
#define Z_MOON 0.0
#define VX_MOON 0.0
#define VY_MOON 0.0
#define Vz_MOON 0.0

// Calculate the force of gravity between two masses
double force(double m1, double m2, double r) {
  return G * m1 * m2 / r * r;
}

int main() {
  // Calculate the acceleration of each planet due to gravity
  double a_sun = force(M_SUN, M_EARTH, 1.518e11) / M_SUN;
  double a_earth = force(M_SUN, M_EARTH, 1.518e11) / M_EARTH;
  double a_moon = force(M_SUN, M_MOON, 3.844e8) / M_MOON;

  // Print the acceleration of each planet
  printf("The acceleration of the Sun is: %.2e m/s^2\n", a_sun);
  printf("The acceleration of the Earth is: %.2e m/s^2\n", a_earth);
  printf("The acceleration of the Moon is: %.2e m/s^2\n", a_moon);

  return 0;
}