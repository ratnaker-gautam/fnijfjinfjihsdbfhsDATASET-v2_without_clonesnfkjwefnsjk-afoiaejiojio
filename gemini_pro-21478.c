//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  double mass;
  double x;
  double y;
  double vx;
  double vy;
} Planet;

int main() {
  // Initialize the planets
  Planet planets[] = {
    {1.0, 0.0, 0.0, 0.0, 0.0},
    {0.1, 1.0, 0.0, 0.0, 0.0},
    {0.01, 2.0, 0.0, 0.0, 0.0},
  };

  // Set the time step
  double dt = 0.01;

  // Run the simulation
  for (int i = 0; i < 10000; i++) {
    // Calculate the forces on each planet
    for (int j = 0; j < 3; j++) {
      for (int k = j + 1; k < 3; k++) {
        double dx = planets[k].x - planets[j].x;
        double dy = planets[k].y - planets[j].y;
        double r = sqrt(dx * dx + dy * dy);
        double f = (planets[j].mass * planets[k].mass) / (r * r);
        double fx = f * dx / r;
        double fy = f * dy / r;
        planets[j].vx += fx * dt / planets[j].mass;
        planets[j].vy += fy * dt / planets[j].mass;
        planets[k].vx -= fx * dt / planets[k].mass;
        planets[k].vy -= fy * dt / planets[k].mass;
      }
    }

    // Update the positions of the planets
    for (int j = 0; j < 3; j++) {
      planets[j].x += planets[j].vx * dt;
      planets[j].y += planets[j].vy * dt;
    }
  }

  // Print the positions of the planets
  for (int j = 0; j < 3; j++) {
    printf("Planet %d: (%.2f, %.2f)\n", j + 1, planets[j].x, planets[j].y);
  }

  return 0;
}