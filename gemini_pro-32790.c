//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define dt 0.001

typedef struct {
  double mass;
  double x, y, z;
  double vx, vy, vz;
} planet;

planet planets[] = {
  {1e24, 0, 0, 0, 0, 0, 0},
  {5.972e21, -5.29e12, 0, 0, -1e3, 0, 0},
  // Add more planets here...
};

int num_planets = sizeof(planets) / sizeof(planet);

void calculate_acceleration(planet *planets, int num_planets) {
  for (int i = 0; i < num_planets; i++) {
    double ax = 0, ay = 0, az = 0;
    for (int j = 0; j < num_planets; j++) {
      if (i == j) continue;
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dz = planets[j].z - planets[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double a = G * planets[j].mass / (r * r * r);
      ax += a * dx;
      ay += a * dy;
      az += a * dz;
    }
    planets[i].vx += ax * dt;
    planets[i].vy += ay * dt;
    planets[i].vz += az * dt;
  }
}

void update_positions(planet *planets, int num_planets) {
  for (int i = 0; i < num_planets; i++) {
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
    planets[i].z += planets[i].vz * dt;
  }
}

int main() {
  // Simulate for 10000 time steps
  for (int i = 0; i < 10000; i++) {
    calculate_acceleration(planets, num_planets);
    update_positions(planets, num_planets);
  }

  // Print the positions of the planets
  for (int i = 0; i < num_planets; i++) {
    printf("%d: (%.2f, %.2f, %.2f)\n", i, planets[i].x / 1e9, planets[i].y / 1e9, planets[i].z / 1e9);
  }

  return 0;
}