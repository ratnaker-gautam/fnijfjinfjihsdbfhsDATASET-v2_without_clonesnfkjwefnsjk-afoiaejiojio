//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 / kg^2
#define AU 1.496e11 // Astronomical unit in meters
#define M 5.972e24 // Mass of Earth in kg

typedef struct {
  double x, y, z; // Position in meters
  double vx, vy, vz; // Velocity in meters per second
  double m; // Mass in kilograms
} Planet;

int main() {
  // Define the planets
  Planet planets[] = {
    {0, 0, 0, 0, 0, 0, M}, // Earth
    {AU, 0, 0, 0, -29780, 0, 0.0033e24}, // Moon
    {0, AU, 0, 29780, 0, 0, 0.0033e24}, // Moon
    {0, 0, AU, 0, 0, 29780, 0.0033e24}, // Moon
  };

  // Define the number of planets
  int nPlanets = sizeof(planets) / sizeof(Planet);

  // Define the time step in seconds
  double dt = 3600; // 1 hour

  // Define the simulation time in seconds
  double t = 0;

  // Run the simulation
  while (t < 86400) { // 1 day
    // Calculate the forces on each planet
    for (int i = 0; i < nPlanets; i++) {
      for (int j = 0; j < nPlanets; j++) {
        if (i != j) {
          // Calculate the distance between the planets
          double dx = planets[i].x - planets[j].x;
          double dy = planets[i].y - planets[j].y;
          double dz = planets[i].z - planets[j].z;
          double r = sqrt(dx * dx + dy * dy + dz * dz);

          // Calculate the gravitational force between the planets
          double f = G * planets[i].m * planets[j].m / (r * r);

          // Calculate the direction of the gravitational force
          double fx = f * dx / r;
          double fy = f * dy / r;
          double fz = f * dz / r;

          // Apply the gravitational force to each planet
          planets[i].vx += fx / planets[i].m * dt;
          planets[i].vy += fy / planets[i].m * dt;
          planets[i].vz += fz / planets[i].m * dt;
        }
      }
    }

    // Update the positions of each planet
    for (int i = 0; i < nPlanets; i++) {
      planets[i].x += planets[i].vx * dt;
      planets[i].y += planets[i].vy * dt;
      planets[i].z += planets[i].vz * dt;
    }

    // Print the positions of each planet
    printf("t = %f\n", t);
    for (int i = 0; i < nPlanets; i++) {
      printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    // Update the time
    t += dt;
  }

  return 0;
}