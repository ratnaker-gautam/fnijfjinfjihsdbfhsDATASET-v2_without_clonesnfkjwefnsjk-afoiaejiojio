//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Sun
#define MASS_SUN 1.989e30

// Define the mass of the Earth
#define MASS_EARTH 5.972e24

// Define the mass of the Moon
#define MASS_MOON 7.348e22

// Define the time step
#define DT 86400

// Define the number of time steps
#define NUM_STEPS 10000

// Define the initial positions and velocities of the Sun, Earth, and Moon
double sun_x[NUM_STEPS], sun_y[NUM_STEPS], sun_vx[NUM_STEPS], sun_vy[NUM_STEPS];
double earth_x[NUM_STEPS], earth_y[NUM_STEPS], earth_vx[NUM_STEPS], earth_vy[NUM_STEPS];
double moon_x[NUM_STEPS], moon_y[NUM_STEPS], moon_vx[NUM_STEPS], moon_vy[NUM_STEPS];

// Initialize the positions and velocities of the Sun, Earth, and Moon
void init_positions() {
  // Sun
  sun_x[0] = 0;
  sun_y[0] = 0;
  sun_vx[0] = 0;
  sun_vy[0] = 0;

  // Earth
  earth_x[0] = 1.5e8;
  earth_y[0] = 0;
  earth_vx[0] = 0;
  earth_vy[0] = 30000;

  // Moon
  moon_x[0] = 1.5e8 + 3.844e8;
  moon_y[0] = 0;
  moon_vx[0] = 0;
  moon_vy[0] = 1000;
}

// Calculate the gravitational force between two bodies
double calc_force(double m1, double m2, double x1, double y1, double x2, double y2) {
  // Calculate the distance between the two bodies
  double dx = x2 - x1;
  double dy = y2 - y1;
  double dist = sqrt(dx * dx + dy * dy);

  // Calculate the gravitational force
  double force = G * m1 * m2 / (dist * dist);

  return force;
}

// Update the positions and velocities of the Sun, Earth, and Moon
void update_positions() {
  // Calculate the gravitational force between the Sun and the Earth
  double force_sun_earth = calc_force(MASS_SUN, MASS_EARTH, sun_x[0], sun_y[0], earth_x[0], earth_y[0]);

  // Calculate the gravitational force between the Sun and the Moon
  double force_sun_moon = calc_force(MASS_SUN, MASS_MOON, sun_x[0], sun_y[0], moon_x[0], moon_y[0]);

  // Calculate the gravitational force between the Earth and the Moon
  double force_earth_moon = calc_force(MASS_EARTH, MASS_MOON, earth_x[0], earth_y[0], moon_x[0], moon_y[0]);

  // Update the positions and velocities of the Earth
  earth_x[1] = earth_x[0] + earth_vx[0] * DT + 0.5 * force_sun_earth / MASS_EARTH * DT * DT;
  earth_y[1] = earth_y[0] + earth_vy[0] * DT + 0.5 * force_sun_earth / MASS_EARTH * DT * DT;
  earth_vx[1] = earth_vx[0] + force_sun_earth / MASS_EARTH * DT;
  earth_vy[1] = earth_vy[0] + force_sun_earth / MASS_EARTH * DT;

  // Update the positions and velocities of the Moon
  moon_x[1] = moon_x[0] + moon_vx[0] * DT + 0.5 * (force_sun_moon + force_earth_moon) / MASS_MOON * DT * DT;
  moon_y[1] = moon_y[0] + moon_vy[0] * DT + 0.5 * (force_sun_moon + force_earth_moon) / MASS_MOON * DT * DT;
  moon_vx[1] = moon_vx[0] + (force_sun_moon + force_earth_moon) / MASS_MOON * DT;
  moon_vy[1] = moon_vy[0] + (force_sun_moon + force_earth_moon) / MASS_MOON * DT;

  // Update the positions and velocities of the Sun
  sun_x[1] = sun_x[0];
  sun_y[1] = sun_y[0];
  sun_vx[1] = sun_vx[0];
  sun_vy[1] = sun_vy[0];

  // Update the positions of the Sun, Earth, and Moon for the next time step
  for (int i = 2; i < NUM_STEPS; i++) {
    // Update the positions and velocities of the Earth
    earth_x[i] = earth_x[i - 1] + earth_vx[i - 1] * DT + 0.5 * force_sun_earth / MASS_EARTH * DT * DT;
    earth_y[i] = earth_y[i - 1] + earth_vy[i - 1] * DT + 0.5 * force_sun_earth / MASS_EARTH * DT * DT;
    earth_vx[i] = earth_vx[i - 1] + force_sun_earth / MASS_EARTH * DT;
    earth_vy[i] = earth_vy[i - 1] + force_sun_earth / MASS_EARTH * DT;

    // Update the positions and velocities of the Moon
    moon_x[i] = moon_x[i - 1] + moon_vx[i - 1] * DT + 0.5 * (force_sun_moon + force_earth_moon) / MASS_MOON * DT * DT;
    moon_y[i] = moon_y[i - 1] + moon_vy[i - 1] * DT + 0.5 * (force_sun_moon + force_earth_moon) / MASS_MOON * DT * DT;
    moon_vx[i] = moon_vx[i - 1] + (force_sun_moon + force_earth_moon) / MASS_MOON * DT;
    moon_vy[i] = moon_vy[i - 1] + (force_sun_moon + force_earth_moon) / MASS_MOON * DT;

    // Update the positions and velocities of the Sun
    sun_x[i] = sun_x[i - 1];
    sun_y[i] = sun_y[i - 1];
    sun_vx[i] = sun_vx[i - 1];
    sun_vy[i] = sun_vy[i - 1];
  }
}

// Print the positions of the Sun, Earth, and Moon
void print_positions() {
  for (int i = 0; i < NUM_STEPS; i++) {
    printf("Sun: (%f, %f)\n", sun_x[i], sun_y[i]);
    printf("Earth: (%f, %f)\n", earth_x[i], earth_y[i]);
    printf("Moon: (%f, %f)\n\n", moon_x[i], moon_y[i]);
  }
}

// Main function
int main() {
  // Initialize the positions and velocities of the Sun, Earth, and Moon
  init_positions();

  // Update the positions and velocities of the Sun, Earth, and Moon
  update_positions();

  // Print the positions of the Sun, Earth, and Moon
  print_positions();

  return 0;
}