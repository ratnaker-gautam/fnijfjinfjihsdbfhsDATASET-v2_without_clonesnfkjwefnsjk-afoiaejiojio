//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the mass of the Earth in kilograms
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters per kilogram per second squared
#define G 6.674e-11

// Define the number of planets in the simulation
#define NUM_PLANETS 10

// Define the radius of the simulation in meters
#define SIMULATION_RADIUS 1e12

// Define the time step in seconds
#define TIME_STEP 100

// Define the structure of a planet
typedef struct {
  double mass; // Mass of the planet in kilograms
  double x; // x-coordinate of the planet in meters
  double y; // y-coordinate of the planet in meters
  double z; // z-coordinate of the planet in meters
  double vx; // x-component of the planet's velocity in meters per second
  double vy; // y-component of the planet's velocity in meters per second
  double vz; // z-component of the planet's velocity in meters per second
} Planet;

// Function to initialize the planets
void initialize_planets(Planet *planets) {
  srand(time(NULL));
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = (double)rand() / (double)RAND_MAX * EARTH_MASS;
    planets[i].x = (double)rand() / (double)RAND_MAX * SIMULATION_RADIUS;
    planets[i].y = (double)rand() / (double)RAND_MAX * SIMULATION_RADIUS;
    planets[i].z = (double)rand() / (double)RAND_MAX * SIMULATION_RADIUS;
    planets[i].vx = (double)rand() / (double)RAND_MAX * 100;
    planets[i].vy = (double)rand() / (double)RAND_MAX * 100;
    planets[i].vz = (double)rand() / (double)RAND_MAX * 100;
  }
}

// Function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *planet1, Planet *planet2, double *fx, double *fy, double *fz) {
  // Calculate the distance between the two planets
  double dx = planet2->x - planet1->x;
  double dy = planet2->y - planet1->y;
  double dz = planet2->z - planet1->z;
  double distance = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force between the two planets
  *fx = G * planet1->mass * planet2->mass * dx / (distance * distance * distance);
  *fy = G * planet1->mass * planet2->mass * dy / (distance * distance * distance);
  *fz = G * planet1->mass * planet2->mass * dz / (distance * distance * distance);
}

// Function to update the positions and velocities of the planets
void update_planets(Planet *planets) {
  // Calculate the gravitational force between each pair of planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      double fx, fy, fz;
      calculate_gravitational_force(&planets[i], &planets[j], &fx, &fy, &fz);

      // Update the accelerations of the two planets
      planets[i].vx += fx / planets[i].mass * TIME_STEP;
      planets[i].vy += fy / planets[i].mass * TIME_STEP;
      planets[i].vz += fz / planets[i].mass * TIME_STEP;
      planets[j].vx -= fx / planets[j].mass * TIME_STEP;
      planets[j].vy -= fy / planets[j].mass * TIME_STEP;
      planets[j].vz -= fz / planets[j].mass * TIME_STEP;
    }
  }

  // Update the positions of the planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x += planets[i].vx * TIME_STEP;
    planets[i].y += planets[i].vy * TIME_STEP;
    planets[i].z += planets[i].vz * TIME_STEP;
  }
}

// Function to print the positions of the planets
void print_planets(Planet *planets) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
  }
}

int main() {
  // Initialize the planets
  Planet planets[NUM_PLANETS];
  initialize_planets(planets);

  // Update the planets for a number of time steps
  for (int i = 0; i < 10000; i++) {
    update_planets(planets);
  }

  // Print the final positions of the planets
  print_planets(planets);

  return 0;
}