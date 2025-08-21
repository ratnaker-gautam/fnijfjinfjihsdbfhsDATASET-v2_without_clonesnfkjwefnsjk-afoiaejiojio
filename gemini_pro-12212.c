//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the earth
#define M_EARTH 5.972e24

// Define the radius of the earth
#define R_EARTH 6.371e6

// Define the number of planets
#define N_PLANETS 100

// Define the maximum number of iterations
#define MAX_ITERATIONS 1000

// Define the time step
#define DT 100

// Structure to represent a planet
typedef struct planet {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
} planet_t;

// Function to calculate the distance between two planets
double distance(planet_t *p1, planet_t *p2) {
  double dx = p1->x - p2->x;
  double dy = p1->y - p2->y;
  double dz = p1->z - p2->z;
  return sqrt(dx * dx + dy * dy + dz * dz);
}

// Function to calculate the gravitational force between two planets
void force(planet_t *p1, planet_t *p2) {
  double r = distance(p1, p2);
  double f = G * p1->m * p2->m / (r * r);
  double dx = p1->x - p2->x;
  double dy = p1->y - p2->y;
  double dz = p1->z - p2->z;
  p1->vx += f * dx / r;
  p1->vy += f * dy / r;
  p1->vz += f * dz / r;
}

// Function to update the position and velocity of a planet
void update(planet_t *p) {
  p->x += p->vx * DT;
  p->y += p->vy * DT;
  p->z += p->vz * DT;
}

// Main function
int main() {
  // Create an array of planets
  planet_t planets[N_PLANETS];
  srand(0);
  for (int i = 0; i < N_PLANETS; i++) {
    // Initialize the planet's position
    planets[i].x = (rand() / (RAND_MAX + 1.0)) * 2 * R_EARTH - R_EARTH;
    planets[i].y = (rand() / (RAND_MAX + 1.0)) * 2 * R_EARTH - R_EARTH;
    planets[i].z = (rand() / (RAND_MAX + 1.0)) * 2 * R_EARTH - R_EARTH;
    // Initialize the planet's velocity
    planets[i].vx = (rand() / (RAND_MAX + 1.0)) * 1000;
    planets[i].vy = (rand() / (RAND_MAX + 1.0)) * 1000;
    planets[i].vz = (rand() / (RAND_MAX + 1.0)) * 1000;
    // Initialize the planet's mass
    planets[i].m = (rand() / (RAND_MAX + 1.0)) * M_EARTH;
  }

  // Simulate the planet's motion
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    // Calculate the force between each pair of planets
    for (int j = 0; j < N_PLANETS; j++) {
      for (int k = j + 1; k < N_PLANETS; k++) {
        force(&planets[j], &planets[k]);
      }
    }

    // Update the position and velocity of each planet
    for (int j = 0; j < N_PLANETS; j++) {
      update(&planets[j]);
    }
  }

  // Print the final position of each planet
  for (int i = 0; i < N_PLANETS; i++) {
    printf("%lf %lf %lf\n", planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}