//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets in solar masses
#define SUN_MASS 1.0
#define MERCURY_MASS 0.0000003301
#define VENUS_MASS 0.000002447
#define EARTH_MASS 0.000003003
#define MARS_MASS 0.0000006417
#define JUPITER_MASS 0.00095479
#define SATURN_MASS 0.00028588
#define URANUS_MASS 0.00004366
#define NEPTUNE_MASS 0.00005151

// Define the gravitational constant in AU^3 / solar mass / day^2
#define G 0.0002959122082855911

// Define the time step in days
#define DT 10

// Define the number of planets
#define NUM_PLANETS 8

// Define the structure of a planet
typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

// Initialize the planets
Planet planets[] = {
  {SUN_MASS, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {MERCURY_MASS, 0.3871, 0.0, 0.0, 0.0, 12.44, 0.0},
  {VENUS_MASS, 0.7233, 0.0, 0.0, 0.0, 10.72, 0.0},
  {EARTH_MASS, 1.0, 0.0, 0.0, 0.0, 10.22, 0.0},
  {MARS_MASS, 1.5237, 0.0, 0.0, 0.0, 8.87, 0.0},
  {JUPITER_MASS, 5.2042, 0.0, 0.0, 0.0, 4.84, 0.0},
  {SATURN_MASS, 9.555, 0.0, 0.0, 0.0, 3.36, 0.0},
  {URANUS_MASS, 19.22, 0.0, 0.0, 0.0, 2.36, 0.0},
  {NEPTUNE_MASS, 30.11, 0.0, 0.0, 0.0, 1.96, 0.0}
};

// Calculate the force on a planet due to gravity
void calculate_force(Planet *p1, Planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double f = G * p1->mass * p2->mass / (r * r);
  p1->vx += f * dx / r;
  p1->vy += f * dy / r;
  p1->vz += f * dz / r;
}

// Update the positions and velocities of the planets
void update_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      calculate_force(&planets[i], &planets[j]);
    }
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
    planets[i].z += planets[i].vz * DT;
  }
}

// Print the positions of the planets
void print_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
  }
}

// Main function
int main() {
  // Update the planets for 1000 days
  for (int i = 0; i < 1000; i++) {
    update_planets();
  }

  // Print the positions of the planets
  print_planets();

  return 0;
}