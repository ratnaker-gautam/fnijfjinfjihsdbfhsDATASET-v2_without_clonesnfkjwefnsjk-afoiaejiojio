//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define M_EARTH 5.972e24 // Earth's mass (kg)
#define M_MOON 7.348e22 // Moon's mass (kg)
#define RADIUS_EARTH 6.371e6 // Earth's radius (m)
#define RADIUS_MOON 1.738e6 // Moon's radius (m)
#define DT 3600 // Time step (s)

typedef struct {
  double x; // x-coordinate (m)
  double y; // y-coordinate (m)
  double z; // z-coordinate (m)
  double vx; // x-velocity (m/s)
  double vy; // y-velocity (m/s)
  double vz; // z-velocity (m/s)
  double m; // Mass (kg)
} Planet;

Planet planets[] = {
  {0, 0, 0, 0, 0, 0, M_EARTH}, // Earth
  {0, RADIUS_MOON, 0, 0, 0, 0, M_MOON} // Moon
};

int main() {
  // Set up the initial conditions
  srand(time(NULL));
  for (int i = 1; i < sizeof(planets) / sizeof(Planet); i++) {
    planets[i].x += (double)(rand() % 1000000) / 1000000 * 1e6; // Randomize the initial position of the planets
    planets[i].y += (double)(rand() % 1000000) / 1000000 * 1e6;
    planets[i].z += (double)(rand() % 1000000) / 1000000 * 1e6;
    planets[i].vx += (double)(rand() % 1000000) / 1000000 * 1e3; // Randomize the initial velocity of the planets
    planets[i].vy += (double)(rand() % 1000000) / 1000000 * 1e3;
    planets[i].vz += (double)(rand() % 1000000) / 1000000 * 1e3;
  }

  // Run the simulation
  for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
    for (int j = i + 1; j < sizeof(planets) / sizeof(Planet); j++) {
      // Calculate the force between the two planets
      double dx = planets[i].x - planets[j].x;
      double dy = planets[i].y - planets[j].y;
      double dz = planets[i].z - planets[j].z;
      double dr = sqrt(dx * dx + dy * dy + dz * dz);
      double F = G * planets[i].m * planets[j].m / (dr * dr);

      // Calculate the acceleration of the two planets
      double ax = F * dx / dr;
      double ay = F * dy / dr;
      double az = F * dz / dr;

      // Update the velocities of the two planets
      planets[i].vx += ax * DT;
      planets[i].vy += ay * DT;
      planets[i].vz += az * DT;
      planets[j].vx -= ax * DT;
      planets[j].vy -= ay * DT;
      planets[j].vz -= az * DT;
    }
  }

  // Print the results
  for (int i = 0; i < sizeof(planets) / sizeof(Planet); i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f) (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
  }

  return 0;
}