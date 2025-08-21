//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Calculate the gravitational force between two objects
double calc_grav_force(double m1, double m2, double r) {
  return (G * m1 * m2) / (r * r);
}

// Calculate the acceleration due to gravity at a given height above the Earth's surface
double calc_grav_accel(double height) {
  double r = R_EARTH + height;
  return G * M_EARTH / (r * r);
}

// Calculate the trajectory of a projectile
void calc_projectile_trajectory(double v0, double theta, double m) {
  // Calculate the initial horizontal and vertical velocity components
  double vx0 = v0 * cos(theta);
  double vy0 = v0 * sin(theta);

  // Calculate the time of flight
  double t_flight = 2 * vy0 / calc_grav_accel(0);

  // Calculate the maximum height reached
  double max_height = (vy0 * vy0) / (2 * calc_grav_accel(0));

  // Calculate the horizontal range
  double range = vx0 * t_flight;

  // Calculate the impact velocity
  double impact_v = sqrt(vx0 * vx0 + vy0 * vy0);

  // Print the results
  printf("Time of flight: %f seconds\n", t_flight);
  printf("Maximum height reached: %f meters\n", max_height);
  printf("Horizontal range: %f meters\n", range);
  printf("Impact velocity: %f meters per second\n", impact_v);
}

// Main function
int main() {
  // Set the initial velocity and angle of the projectile
  double v0 = 100;  // meters per second
  double theta = 45; // degrees

  // Calculate the trajectory of the projectile
  calc_projectile_trajectory(v0, theta * M_PI / 180, 1);  // Convert theta to radians

  return 0;
}