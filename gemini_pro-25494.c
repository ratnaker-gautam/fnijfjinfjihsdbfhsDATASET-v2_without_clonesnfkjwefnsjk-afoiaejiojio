//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.67408e-11
#define NUM_PLANETS 100

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} planet;

int main() {
  // Create an array of planets
  planet planets[NUM_PLANETS];

  // Initialize the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = 1e24;
    planets[i].x = (double)rand() / RAND_MAX * 1e12;
    planets[i].y = (double)rand() / RAND_MAX * 1e12;
    planets[i].z = (double)rand() / RAND_MAX * 1e12;
        
    // make them orbit around (0,0,0)
    planets[i].vx = (double)rand() / RAND_MAX * 1e3;
    planets[i].vy = (double)rand() / RAND_MAX * 1e3;
    planets[i].vz = (double)rand() / RAND_MAX * 1e3;
  }

  // Simulate the planets
  for (int t = 0; t < 100000; t++) {
    // Calculate the gravitational forces between the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
      for (int j = i + 1; j < NUM_PLANETS; j++) {
        double dx = planets[i].x - planets[j].x;
        double dy = planets[i].y - planets[j].y;
        double dz = planets[i].z - planets[j].z;
        double distance = sqrt(dx * dx + dy * dy+ dz * dz);
        double force = G * planets[i].mass * planets[j].mass / (distance * distance);
        double ax = force * dx / distance;
        double ay = force * dy / distance;
        double az = force * dz / distance;
        planets[i].vx += ax * 1;
        planets[i].vy += ay * 1;
        planets[i].vz += az *1;
        planets[j].vx -= ax * 1;
        planets[j].vy -= ay * 1;
        planets[j].vz -= az * 1;
      }
    }

    // Update the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
      planets[i].x += planets[i].vx * 1;
      planets[i].y += planets[i].vy * 1;
      planets[i].z += planets[i].vz * 1;
    }
  }

  // Print the positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y,planets[i].z);
  }

  return 0;
}