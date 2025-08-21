//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Mass of the Earth in kg
#define EARTH_MASS 5.972e24

// Gravitational constant in N m^2 / kg^2
#define G 6.674e-11

// Time step in seconds
#define DT 100

// Number of planets
#define NUM_PLANETS 10

// Define a planet struct
typedef struct planet {
  double mass; // Mass in kg
  double x;    // Position in meters
  double y;    // Position in meters
  double vx;   // Velocity in meters per second
  double vy;   // Velocity in meters per second
} planet;

// Create an array of planets
planet planets[NUM_PLANETS];

// Initialize the planets
void init_planets() {
  // Set the mass of each planet
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = 1e24;
  }

  // Set the initial position and velocity of each planet
  planets[0].x = 0;
  planets[0].y = 0;
  planets[0].vx = 0;
  planets[0].vy = 0;
  for (int i = 1; i < NUM_PLANETS; i++) {
    planets[i].x = i * 1e8;
    planets[i].y = 0;
    planets[i].vx = 0;
    planets[i].vy = sqrt(G * EARTH_MASS / (i * 1e8));
  }
}

// Update the positions and velocities of the planets
void update_planets() {
  // Calculate the gravitational force between each pair of planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      // Calculate the distance between the two planets
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double r = sqrt(dx * dx + dy * dy);

      // Calculate the gravitational force between the two planets
      double f = G * planets[i].mass * planets[j].mass / (r * r);

      // Calculate the acceleration on each planet due to the gravitational force
      double ax = f * dx / r;
      double ay = f * dy / r;

      // Update the velocities of the planets
      planets[i].vx += ax * DT;
      planets[i].vy += ay * DT;
      planets[j].vx -= ax * DT;
      planets[j].vy -= ay * DT;
    }
  }

  // Update the positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

// Main function
int main() {
  // Initialize the planets
  init_planets();

  // Update the planets' positions and velocities for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_planets();
  }

  // Print the final positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
  }

  return 0;
}