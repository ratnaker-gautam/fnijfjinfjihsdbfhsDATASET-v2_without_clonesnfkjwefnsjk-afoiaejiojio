//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159265358979323846

typedef struct {
  double mass;
  double x, y, z;
  double vx, vy, vz;
} Planet;

int main() {
  // Create a list of planets
  Planet planets[] = {
    {1.989e30, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 1.5e11, 0, 0, 0, 30000}, // Earth
    {7.348e22, 2.4e11, 0, 0, 0, 24000}, // Mars
    {1.899e27, 7.785e11, 0, 0, 0, 13000}, // Jupiter
    {5.685e26, 1.433e12, 0, 0, 0, 9000}, // Saturn
    {8.683e25, 2.875e12, 0, 0, 0, 6000}, // Uranus
    {1.024e26, 4.503e12, 0, 0, 0, 5000}, // Neptune
  };

  // Initialize the simulation
  int n = sizeof(planets) / sizeof(Planet);
  double t = 0;
  double dt = 1000;

  // Run the simulation
  while (1) {
    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
        double dx = planets[j].x - planets[i].x;
        double dy = planets[j].y - planets[i].y;
        double dz = planets[j].z - planets[i].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * planets[i].mass * planets[j].mass / (r * r);
        double fx = f * dx / r;
        double fy = f * dy / r;
        double fz = f * dz / r;
        planets[i].vx -= fx / planets[i].mass * dt;
        planets[i].vy -= fy / planets[i].mass * dt;
        planets[i].vz -= fz / planets[i].mass * dt;
        planets[j].vx += fx / planets[j].mass * dt;
        planets[j].vy += fy / planets[j].mass * dt;
        planets[j].vz += fz / planets[j].mass * dt;
      }
    }

    // Update the positions of the planets
    for (int i = 0; i < n; i++) {
      planets[i].x += planets[i].vx * dt;
      planets[i].y += planets[i].vy * dt;
      planets[i].z += planets[i].vz * dt;
    }

    // Print the positions of the planets
    for (int i = 0; i < n; i++) {
      printf("%d %e %e %e\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    // Update the time
    t += dt;
  }

  return 0;
}