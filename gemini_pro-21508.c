//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the Earth in Earth masses
#define SUN_MASS 333000.0
#define EARTH_MASS 1.0

// Define the gravitational constant
#define G 6.67408e-11

// Define the time step
#define DT 86400.0 // 1 day in seconds

// Define the number of time steps
#define NUM_STEPS 1000

// Define the initial positions and velocities of the Sun and the Earth
double sun_x[NUM_STEPS], sun_y[NUM_STEPS], sun_vx[NUM_STEPS], sun_vy[NUM_STEPS];
double earth_x[NUM_STEPS], earth_y[NUM_STEPS], earth_vx[NUM_STEPS], earth_vy[NUM_STEPS];

int main() {
  // Initialize the positions and velocities of the Sun and the Earth
  sun_x[0] = 0.0;
  sun_y[0] = 0.0;
  sun_vx[0] = 0.0;
  sun_vy[0] = 0.0;

  earth_x[0] = 1.0;
  earth_y[0] = 0.0;
  earth_vx[0] = 0.0;
  earth_vy[0] = 2 * M_PI;

  printf("%f\n",earth_vy[0]);
  // Simulate the motion of the Sun and the Earth
  for (int i = 1; i < NUM_STEPS; i++) {
    // Calculate the gravitational force between the Sun and the Earth
    double dx = earth_x[i-1] - sun_x[i-1];
    double dy = earth_y[i-1] - sun_y[i-1];
    double r = sqrt(dx * dx + dy * dy);
    double f = G * SUN_MASS * EARTH_MASS / (r * r);

    // Calculate the acceleration of the Sun and the Earth
    double ax_sun = f * dx / r;
    double ay_sun = f * dy / r;
    double ax_earth = -ax_sun;
    double ay_earth = -ay_sun;

    // Update the positions and velocities of the Sun and the Earth
    sun_x[i] = sun_x[i-1] + sun_vx[i-1] * DT + 0.5 * ax_sun * DT * DT;
    sun_y[i] = sun_y[i-1] + sun_vy[i-1] * DT + 0.5 * ay_sun * DT * DT;
    sun_vx[i] = sun_vx[i-1] + ax_sun * DT;
    sun_vy[i] = sun_vy[i-1] + ay_sun * DT;

    earth_x[i] = earth_x[i-1] + earth_vx[i-1] * DT + 0.5 * ax_earth * DT * DT;
    earth_y[i] = earth_y[i-1] + earth_vy[i-1] * DT + 0.5 * ay_earth * DT * DT;
    earth_vx[i] = earth_vx[i-1] + ax_earth * DT;
    earth_vy[i] = earth_vy[i-1] + ay_earth * DT;
    printf("%f\n",earth_vy[i]);
    // Print the positions of the Sun and the Earth
    printf("%f %f\n", earth_x[i], earth_y[i]);
  }

  return 0;
}