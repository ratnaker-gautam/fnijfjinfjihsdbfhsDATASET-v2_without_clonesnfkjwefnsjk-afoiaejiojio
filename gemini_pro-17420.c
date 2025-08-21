//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in N m^2 / kg^2
#define dt 1000.0 // Time step in seconds

// Define a planet
typedef struct {
  double x, y, z; // Position in meters
  double vx, vy, vz; // Velocity in meters per second
  double m; // Mass in kilograms
} planet;

// Initialize the planets
planet planets[] = {
  {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.989e+30}, // Sun
  {5.79e+10, 0.0, 0.0, 0.0, 12.44, 0.0, 3.302e+23}, // Mercury
  {1.082e+11, 0.0, 0.0, 0.0, 24.58, 0.0, 4.869e+24}, // Venus
  {1.5e+11, 0.0, 0.0, 0.0, 30.0, 0.0, 5.972e+24}, // Earth
  {2.28e+11, 0.0, 0.0, 0.0, 24.1, 0.0, 6.417e+23}, // Mars
  {7.78e+11, 0.0, 0.0, 0.0, 13.1, 0.0, 1.899e+27}, // Jupiter
  {1.43e+12, 0.0, 0.0, 0.0, 9.7, 0.0, 5.685e+26}, // Saturn
  {2.87e+12, 0.0, 0.0, 0.0, 6.8, 0.0, 8.683e+25}, // Uranus
  {4.49e+12, 0.0, 0.0, 0.0, 5.4, 0.0, 1.024e+26} // Neptune
};

// Calculate the force between two planets
void calculateForce(planet *p1, planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx*dx + dy*dy + dz*dz);
  double f = G * p1->m * p2->m / (r*r);
  p1->vx -= f * dx / r;
  p1->vy -= f * dy / r;
  p1->vz -= f * dz / r;
  p2->vx += f * dx / r;
  p2->vy += f * dy / r;
  p2->vz += f * dz / r;
}

// Update the positions and velocities of the planets
void updatePlanets() {
  for (int i = 0; i < 9; i++) {
    for (int j = i + 1; j < 9; j++) {
      calculateForce(&planets[i], &planets[j]);
    }
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
    planets[i].z += planets[i].vz * dt;
  }
}

// Print the positions of the planets
void printPlanets() {
  for (int i = 0; i < 9; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
  }
}

// Main function
int main() {
  // Simulate the solar system for 1000 years
  for (int i = 0; i < 10000; i++) {
    updatePlanets();
  }

  // Print the final positions of the planets
  printPlanets();

  return 0;
}