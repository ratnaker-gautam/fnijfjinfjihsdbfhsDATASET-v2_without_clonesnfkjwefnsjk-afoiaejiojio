//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Sun
#define SUN_MASS 1.989e30

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Sun
#define SUN_RADIUS 6.955e8

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 3600

// Create a struct to represent a planet
typedef struct {
  double mass;
  double radius;
  double x;
  double y;
  double vx;
  double vy;
} Planet;

// Create a function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *p1, Planet *p2) {
  // Calculate the distance between the two planets
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double distance = sqrt(dx * dx + dy * dy);

  // Calculate the gravitational force
  double force = G * p1->mass * p2->mass / (distance * distance);

  // Calculate the direction of the force
  double angle = atan2(dy, dx);

  // Apply the force to the first planet
  p1->vx += force * cos(angle) / p1->mass * DT;
  p1->vy += force * sin(angle) / p1->mass * DT;

  // Apply the force to the second planet
  p2->vx -= force * cos(angle) / p2->mass * DT;
  p2->vy -= force * sin(angle) / p2->mass * DT;
}

// Create a function to update the position of a planet
void update_planet(Planet *p) {
  // Update the position of the planet
  p->x += p->vx * DT;
  p->y += p->vy * DT;
}

// Create a function to simulate the motion of the planets
void simulate(Planet *planets, int num_planets, int num_steps) {
  // For each time step
  for (int i = 0; i < num_steps; i++) {
    // For each planet
    for (int j = 0; j < num_planets; j++) {
      // For each other planet
      for (int k = j + 1; k < num_planets; k++) {
        // Calculate the gravitational force between the two planets
        calculate_gravitational_force(&planets[j], &planets[k]);
      }
    }

    // For each planet
    for (int j = 0; j < num_planets; j++) {
      // Update the position of the planet
      update_planet(&planets[j]);
    }
  }
}

// Create a function to print the position of the planets
void print_planets(Planet *planets, int num_planets) {
  // For each planet
  for (int i = 0; i < num_planets; i++) {
    // Print the position of the planet
    printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
  }
}

// Create a main function
int main() {
  // Create an array of planets
  Planet planets[] = {
    {SUN_MASS, SUN_RADIUS, 0, 0, 0, 0},
    {EARTH_MASS, EARTH_RADIUS, 1.5e11, 0, 0, 29780},
  };

  // Simulate the motion of the planets
  simulate(planets, 2, 10000);

  // Print the position of the planets
  print_planets(planets, 2);

  return 0;
}