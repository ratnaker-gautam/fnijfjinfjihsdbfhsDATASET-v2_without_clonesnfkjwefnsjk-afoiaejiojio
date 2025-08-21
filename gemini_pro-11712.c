//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define dt 0.001 // Time step
#define num_planets 100 // Number of planets

typedef struct {
  double mass; // Mass
  double x, y, z; // Position
  double vx, vy, vz; // Velocity
} Planet;

Planet planets[num_planets];

void init() {
  for (int i = 0; i < num_planets; i++) {
    planets[i].mass = 1e24; // Assume all planets have the same mass
    planets[i].x = (double)rand() / RAND_MAX * 1e12; // Random position within a 1e12m cube
    planets[i].y = (double)rand() / RAND_MAX * 1e12;
    planets[i].z = (double)rand() / RAND_MAX * 1e12;
    planets[i].vx = 0; // Initial velocity is zero
    planets[i].vy = 0;
    planets[i].vz = 0;
  }
}

void update_forces() {
  for (int i = 0; i < num_planets; i++) {
    double f_x = 0, f_y = 0, f_z = 0; // Initialize forces to zero
    for (int j = 0; j < num_planets; j++) {
      if (i == j) continue; // Skip self-interaction
      // Calculate the force between planet i and planet j
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dz = planets[j].z - planets[i].z;
      double r = sqrt(dx*dx + dy*dy + dz*dz);
      double f = G * planets[i].mass * planets[j].mass / (r*r*r);
      f_x += f * dx / r;
      f_y += f * dy / r;
      f_z += f * dz / r;
    }
    // Update the force on planet i
    planets[i].vx += f_x * dt;
    planets[i].vy += f_y * dt;
    planets[i].vz += f_z * dt;
  }
}

void update_positions() {
  for (int i = 0; i < num_planets; i++) {
    // Update the position of planet i
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
    planets[i].z += planets[i].vz * dt;
  }
}

int main() {
  init();

  for (int t = 0; t < 10000; t++) { // Simulate for 10000 time steps
    update_forces();
    update_positions();
  }

  printf("Simulation complete!\n");
  return 0;
}