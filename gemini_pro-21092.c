//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the planets in Earth masses.
#define MASS_SUN    1.
#define MASS_MERCURY 0.055
#define MASS_VENUS   0.815
#define MASS_EARTH   1.
#define MASS_MARS    0.107
#define MASS_JUPITER 317.8
#define MASS_SATURN  95.2
#define MASS_URANUS  14.6
#define MASS_NEPTUNE 17.2

// Define the gravitational constant.
#define G 6.674e-11

// Define the time step.
#define DT 86400. // 1 day

// Define the number of planets.
#define NUM_PLANETS 8

// Define the structure of a planet.
typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

// Define the array of planets.
Planet planets[NUM_PLANETS] = {
  {MASS_SUN,    0.,    0.,    0.,    0.,    0.,    0.},
  {MASS_MERCURY, 57.9e9, 0.,    0.,    0., 12.4e3, 0.},
  {MASS_VENUS,   108.2e9, 0.,    0.,    0.,  8.5e3, 0.},
  {MASS_EARTH,   149.6e9, 0.,    0.,    0.,  7.9e3, 0.},
  {MASS_MARS,    227.9e9, 0.,    0.,    0.,  5.5e3, 0.},
  {MASS_JUPITER, 778.5e9, 0.,    0.,    0.,  13.1e3, 0.},
  {MASS_SATURN,  1433.5e9, 0.,    0.,    0.,   9.7e3, 0.},
  {MASS_URANUS,  2872.46e9, 0.,    0.,    0.,   6.8e3, 0.},
  {MASS_NEPTUNE, 4495.06e9, 0.,    0.,    0.,   5.4e3, 0.}
};

// Calculate the force on a planet due to the gravitational interaction with the other planets.
void calculate_force(Planet *planet) {
  double fx = 0.;
  double fy = 0.;
  double fz = 0.;
  for (int i = 0; i < NUM_PLANETS; i++) {
    if (i != planet - planets) {
      double dx = planet->x - planets[i].x;
      double dy = planet->y - planets[i].y;
      double dz = planet->z - planets[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double force = G * planet->mass * planets[i].mass / r / r;
      fx += force * dx / r;
      fy += force * dy / r;
      fz += force * dz / r;
    }
  }
  planet->vx += fx * DT / planet->mass;
  planet->vy += fy * DT / planet->mass;
  planet->vz += fz * DT / planet->mass;
}

// Update the position of a planet.
void update_position(Planet *planet) {
  planet->x += planet->vx * DT;
  planet->y += planet->vy * DT;
  planet->z += planet->vz * DT;
}

// Main function.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Set the initial positions and velocities of the planets.
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x = 0.;
    planets[i].y = 0.;
    planets[i].z = 0.;
    planets[i].vx = 0.;
    planets[i].vy = 0.;
    planets[i].vz = 0.;
  }

  // Simulate the solar system for 100000 days.
  for (int i = 0; i < 100000; i++) {
    // Calculate the force on each planet.
    for (int j = 0; j < NUM_PLANETS; j++) {
      calculate_force(&planets[j]);
    }

    // Update the position of each planet.
    for (int j = 0; j < NUM_PLANETS; j++) {
      update_position(&planets[j]);
    }
  }

  // Print the final positions of the planets.
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d:\n", i + 1);
    printf("  x = %e\n", planets[i].x);
    printf("  y = %e\n", planets[i].y);
    printf("  z = %e\n", planets[i].z);
    printf("\n");
  }

  return 0;
}