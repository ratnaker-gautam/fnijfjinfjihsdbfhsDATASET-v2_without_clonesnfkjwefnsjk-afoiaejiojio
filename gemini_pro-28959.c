//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the planet
#define MASS 1.0e24

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 100

// Define the number of planets
#define NUM_PLANETS 10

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
void initialize_planets(Planet *planets) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = MASS;
    planets[i].x = rand() / (double)RAND_MAX;
    planets[i].y = rand() / (double)RAND_MAX;
    planets[i].z = rand() / (double)RAND_MAX;
    planets[i].vx = 0;
    planets[i].vy = 0;
    planets[i].vz = 0;
  }
}

// Calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2, double *fx, double *fy, double *fz) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double f = G * p1->mass * p2->mass / (r * r);
  *fx = f * dx / r;
  *fy = f * dy / r;
  *fz = f * dz / r;
}

// Update the velocity and position of a planet
void update_planet(Planet *p, double fx, double fy, double fz) {
  p->vx += fx / p->mass * DT;
  p->vy += fy / p->mass * DT;
  p->vz += fz / p->mass * DT;
  p->x += p->vx * DT;
  p->y += p->vy * DT;
  p->z += p->vz * DT;
}

// Main program
int main() {
  // Initialize the planets
  Planet planets[NUM_PLANETS];
  initialize_planets(planets);

  // Simulate the planets
  for (int i = 0; i < 1000; i++) {
    // Calculate the forces between the planets
    for (int j = 0; j < NUM_PLANETS; j++) {
      for (int k = j + 1; k < NUM_PLANETS; k++) {
        double fx, fy, fz;
        calculate_force(&planets[j], &planets[k], &fx, &fy, &fz);
        update_planet(&planets[j], fx, fy, fz);
        update_planet(&planets[k], -fx, -fy, -fz);
      }
    }

    // Print the positions of the planets
    for (int j = 0; j < NUM_PLANETS; j++) {
      printf("%f %f %f\n", planets[j].x, planets[j].y, planets[j].z);
    }
    printf("\n");
  }

  return 0;
}