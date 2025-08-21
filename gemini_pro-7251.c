//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define M_EARTH 5.972e24

// Define the radius of the Earth.
#define R_EARTH 6.371e6

// Define the number of planets.
#define N_PLANETS 10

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

// Create an array of planets.
Planet planets[N_PLANETS];

// Initialize the planets.
void init_planets() {
  for (int i = 0; i < N_PLANETS; i++) {
    // Generate a random mass for the planet.
    planets[i].mass = (double)rand() / RAND_MAX * 1e24;

    // Generate a random position for the planet.
    planets[i].x = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    planets[i].y = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
    planets[i].z = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;

    // Generate a random velocity for the planet.
    planets[i].vx = (double)rand() / RAND_MAX * 1000;
    planets[i].vy = (double)rand() / RAND_MAX * 1000;
    planets[i].vz = (double)rand() / RAND_MAX * 1000;
  }
}

// Update the positions and velocities of the planets.
void update_planets(double dt) {
  for (int i = 0; i < N_PLANETS; i++) {
    // Calculate the force on the planet due to gravity.
    double fx = 0;
    double fy = 0;
    double fz = 0;
    for (int j = 0; j < N_PLANETS; j++) {
      if (i == j) {
        continue;
      }

      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dz = planets[j].z - planets[i].z;

      double r = sqrt(dx * dx + dy * dy + dz * dz);

      fx += G * planets[i].mass * planets[j].mass * dx / (r * r * r);
      fy += G * planets[i].mass * planets[j].mass * dy / (r * r * r);
      fz += G * planets[i].mass * planets[j].mass * dz / (r * r * r);
    }

    // Update the velocity of the planet.
    planets[i].vx += fx * dt / planets[i].mass;
    planets[i].vy += fy * dt / planets[i].mass;
    planets[i].vz += fz * dt / planets[i].mass;

    // Update the position of the planet.
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
    planets[i].z += planets[i].vz * dt;
  }
}

// Draw the planets.
void draw_planets() {
  for (int i = 0; i < N_PLANETS; i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
  }
}

// Main function.
int main() {
  // Initialize the planets.
  init_planets();

  // Update the planets for a period of time.
  for (int i = 0; i < 1000; i++) {
    update_planets(0.01);
  }

  // Draw the planets.
  draw_planets();

  return 0;
}