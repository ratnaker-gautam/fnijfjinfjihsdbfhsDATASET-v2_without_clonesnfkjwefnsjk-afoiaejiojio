//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <math.h>

// Our Universe
typedef struct {
  double mass;
  double x, y, z;
  double vx, vy, vz;
} Planet;

// The gravitational constant
#define G 6.67408e-11

// The number of planets in our simulation
#define NUM_PLANETS 10

// Our main function
int main() {
  // Create our planets
  Planet planets[NUM_PLANETS];
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = 1e24; // 1e24 kg is the mass of the Earth
    planets[i].x = i * 1e11; // 1e11 m is 100,000 km
    planets[i].y = 0;
    planets[i].z = 0;
    planets[i].vx = 0; // m/s
    planets[i].vy = 0; // m/s
    planets[i].vz = 0; // m/s
  }

  // Run our simulation for 1000 time steps
  double dt = 1000; // s
  for (int t = 0; t < 1000; t++) {
    // Calculate the gravitational force on each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
      double fx = 0; // N
      double fy = 0; // N
      double fz = 0; // N
      for (int j = 0; j < NUM_PLANETS; j++) {
        if (i == j) continue; // Don't calculate the force on itself
        double dx = planets[j].x - planets[i].x; // m
        double dy = planets[j].y - planets[i].y; // m
        double dz = planets[j].z - planets[i].z; // m
        double r = sqrt(dx * dx + dy * dy + dz * dz); // m
        double f = G * planets[i].mass * planets[j].mass / (r * r); // N
        fx += f * dx / r; // N
        fy += f * dy / r; // N
        fz += f * dz / r; // N
      }

      // Update the planet's velocity
      planets[i].vx += fx / planets[i].mass * dt; // m/s
      planets[i].vy += fy / planets[i].mass * dt; // m/s
      planets[i].vz += fz / planets[i].mass * dt; // m/s
    }

    // Update the planet's position
    for (int i = 0; i < NUM_PLANETS; i++) {
      planets[i].x += planets[i].vx * dt; // m
      planets[i].y += planets[i].vy * dt; // m
      planets[i].z += planets[i].vz * dt; // m
    }
  }

  // Print the final positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}