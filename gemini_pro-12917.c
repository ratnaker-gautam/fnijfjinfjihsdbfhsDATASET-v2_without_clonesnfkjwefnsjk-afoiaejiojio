//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and Earth in kilograms
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 3600

// Define the number of time steps
#define N 10000

// Define the initial positions and velocities of the Sun and Earth
double sun_x[N], sun_y[N], sun_vx[N], sun_vy[N];
double earth_x[N], earth_y[N], earth_vx[N], earth_vy[N];

// Calculate the distance between the Sun and Earth
double distance(double x1, double y1, double x2, double y2) {
  return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

// Calculate the gravitational force between the Sun and Earth
double force(double m1, double m2, double r) {
  return G * m1 * m2 / (r * r);
}

// Update the positions and velocities of the Sun and Earth
void update(double m1, double m2, double x1[], double y1[], double vx1[], double vy1[], double x2[], double y2[], double vx2[], double vy2[]) {
  // Calculate the distance between the Sun and Earth
  double r = distance(x1[0], y1[0], x2[0], y2[0]);

  // Calculate the gravitational force between the Sun and Earth
  double f = force(m1, m2, r);

  // Update the positions of the Sun and Earth
  x1[0] += vx1[0] * DT;
  y1[0] += vy1[0] * DT;
  x2[0] += vx2[0] * DT;
  y2[0] += vy2[0] * DT;

  // Update the velocities of the Sun and Earth
  vx1[0] += -f * (x1[0] - x2[0]) / m1 * DT;
  vy1[0] += -f * (y1[0] - y2[0]) / m1 * DT;
  vx2[0] += f * (x1[0] - x2[0]) / m2 * DT;
  vy2[0] += f * (y1[0] - y2[0]) / m2 * DT;
}

// Main function
int main() {
  // Initialize the positions and velocities of the Sun and Earth
  sun_x[0] = 0;
  sun_y[0] = 0;
  sun_vx[0] = 0;
  sun_vy[0] = 0;
  earth_x[0] = 1.5e11;
  earth_y[0] = 0;
  earth_vx[0] = 0;
  earth_vy[0] = 30000;

  // Update the positions and velocities of the Sun and Earth for N time steps
  for (int i = 0; i < N; i++) {
    update(SUN_MASS, EARTH_MASS, sun_x, sun_y, sun_vx, sun_vy, earth_x, earth_y, earth_vx, earth_vy);
  }
  printf("sun.x,sun.y,sun.vx,sun.vy,earth.x,earth.y,earth.vx,earth.vy\n");
  // Print the positions and velocities of the Sun and Earth
  for (int i = 0; i < N; i++) {
    printf("%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n", sun_x[i], sun_y[i], sun_vx[i], sun_vy[i], earth_x[i], earth_y[i], earth_vx[i], earth_vy[i]);
  }

  return 0;
}