//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the planets (in Earth masses)
#define M_SUN 1.0
#define M_MERCURY 0.0553
#define M_VENUS 0.815
#define M_EARTH 1.0
#define M_MARS 0.1074
#define M_JUPITER 317.89
#define M_SATURN 95.15
#define M_URANUS 14.536
#define M_NEPTUNE 17.147

// Define the gravitational constant (in AU^3 / Earth masses / day^2)
#define G 0.0002959122082855911

// Define the time step (in days)
#define DT 0.001

// Define the number of planets
#define N_PLANETS 8

// Define the structure of a planet
typedef struct {
  double m; // Mass (in Earth masses)
  double x; // Position (in AU)
  double y; // Position (in AU)
  double z; // Position (in AU)
  double vx; // Velocity (in AU/day)
  double vy; // Velocity (in AU/day)
  double vz; // Velocity (in AU/day)
} planet;

// Create an array of planets
planet planets[N_PLANETS] = {
  {M_SUN, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
  {M_MERCURY, 0.3871, 0.0, 0.0, 0.0, 12.44, 0.0}, // Mercury
  {M_VENUS, 0.7233, 0.0, 0.0, 0.0, 7.28, 0.0}, // Venus
  {M_EARTH, 1.0, 0.0, 0.0, 0.0, 3.0, 0.0}, // Earth
  {M_MARS, 1.5237, 0.0, 0.0, 0.0, 1.88, 0.0}, // Mars
  {M_JUPITER, 5.203, 0.0, 0.0, 0.0, 0.44, 0.0}, // Jupiter
  {M_SATURN, 9.539, 0.0, 0.0, 0.0, 0.32, 0.0}, // Saturn
  {M_URANUS, 19.191, 0.0, 0.0, 0.0, 0.24, 0.0}, // Uranus
  {M_NEPTUNE, 30.069, 0.0, 0.0, 0.0, 0.18, 0.0}, // Neptune
};

// Calculate the force on a planet from all other planets
void calculate_forces(planet *planets) {
  // Loop over all planets
  for (int i = 0; i < N_PLANETS; i++) {
    // Reset the force on the planet to zero
    planets[i].vx = 0.0;
    planets[i].vy = 0.0;
    planets[i].vz = 0.0;

    // Loop over all other planets
    for (int j = 0; j < N_PLANETS; j++) {
      if (i == j) continue;

      // Calculate the distance between the two planets
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dz = planets[j].z - planets[i].z;
      double r = sqrt(dx*dx + dy*dy + dz*dz);

      // Calculate the force between the two planets
      double f = G * planets[i].m * planets[j].m / (r*r);

      // Add the force to the planet's acceleration
      planets[i].vx += f * dx / r;
      planets[i].vy += f * dy / r;
      planets[i].vz += f * dz / r;
    }
  }
}

// Update the positions and velocities of the planets
void update_planets(planet *planets) {
  // Loop over all planets
  for (int i = 0; i < N_PLANETS; i++) {
    // Update the planet's position
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
    planets[i].z += planets[i].vz * DT;

    // Update the planet's velocity
    planets[i].vx += planets[i].vx * DT;
    planets[i].vy += planets[i].vy * DT;
    planets[i].vz += planets[i].vz * DT;
  }
}

// Print the positions and velocities of the planets
void print_planets(planet *planets) {
  // Loop over all planets
  for (int i = 0; i < N_PLANETS; i++) {
    // Print the planet's position and velocity
    printf("Planet %d: (%.2f, %.2f, %.2f) (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
  }
}

// Main function
int main() {
  // Calculate the forces on the planets
  calculate_forces(planets);

  // Update the positions and velocities of the planets
  update_planets(planets);

  // Print the positions and velocities of the planets
  print_planets(planets);

  return 0;
}