//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the planet
#define MASS 10000000000000000000.0

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 0.001

// Define the number of planets
#define N 100

// Define the planet struct
typedef struct {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
} Planet;

// Initialize the planets
void init_planets(Planet *planets) {
  for (int i = 0; i < N; i++) {
    // Set the initial position of the planet
    planets[i].x = (double)rand() / (double)RAND_MAX * 100000.0;
    planets[i].y = (double)rand() / (double)RAND_MAX * 100000.0;
    planets[i].z = (double)rand() / (double)RAND_MAX * 100000.0;

    // Set the initial velocity of the planet
    planets[i].vx = 0.0;
    planets[i].vy = 0.0;
    planets[i].vz = 0.0;

    // Set the mass of the planet
    planets[i].m = 100000000.0;
  }
}

// Update the velocities of the planets
void update_velocities(Planet *planets) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i == j) {
        continue;
      }

      // Calculate the distance between the two planets
      double dx = planets[i].x - planets[j].x;
      double dy = planets[i].y - planets[j].y;
      double dz = planets[i].z - planets[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      // Calculate the gravitational force between the two planets
      double f = G * planets[i].m * planets[j].m / (r * r);

      // Update the velocities of the two planets
      planets[i].vx += f * dx / r * DT;
      planets[i].vy += f * dy / r * DT;
      planets[i].vz += f * dz / r * DT;

      planets[j].vx -= f * dx / r * DT;
      planets[j].vy -= f * dy / r * DT;
      planets[j].vz -= f * dz / r * DT;
    }
  }
}

// Update the positions of the planets
void update_positions(Planet *planets) {
  for (int i = 0; i < N; i++) {
    // Update the position of the planet
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
    planets[i].z += planets[i].vz * DT;
  }
}

// Main function
int main() {
  // Create the planets
  Planet planets[N];

  // Initialize the planets
  init_planets(planets);

  // Update the velocities of the planets
  update_velocities(planets);

  // Update the positions of the planets
  update_positions(planets);

  // Print the positions of the planets
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}