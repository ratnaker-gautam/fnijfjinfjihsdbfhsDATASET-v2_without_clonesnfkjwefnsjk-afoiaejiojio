//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Planet structure
typedef struct {
  double mass; // Mass in kilograms
  double x; // X-coordinate in meters
  double y; // Y-coordinate in meters
  double vx; // X-velocity in meters per second
  double vy; // Y-velocity in meters per second
} Planet;

// Initialize a planet with the given parameters
Planet initPlanet(double mass, double x, double y, double vx, double vy) {
  Planet p = {mass, x, y, vx, vy};
  return p;
}

// Calculate the distance between two planets
double distance(Planet p1, Planet p2) {
  return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Calculate the gravitational force between two planets
double force(Planet p1, Planet p2) {
  return (G * p1.mass * p2.mass) / pow(distance(p1, p2), 2);
}

// Calculate the acceleration of a planet due to the gravitational force of another planet
double acceleration(Planet p1, Planet p2) {
  double dist = distance(p1, p2);
  double force_mag = force(p1, p2);
  return force_mag / p1.mass * (p2.x - p1.x) / dist;
}

// Update the velocity and position of a planet based on the gravitational force of another planet
void updatePlanet(Planet *p1, Planet p2, double dt) {
  double ax = acceleration(*p1, p2);
  double ay = acceleration(*p1, p2);

  // Update velocity
  p1->vx += ax * dt;
  p1->vy += ay * dt;

  // Update position
  p1->x += p1->vx * dt;
  p1->y += p1->vy * dt;
}

// Simulate the motion of a system of planets
void simulate(Planet planets[], int num_planets, double dt) {
  for (int i = 0; i < num_planets; i++) {
    for (int j = i + 1; j < num_planets; j++) {
      updatePlanet(&planets[i], planets[j], dt);
      updatePlanet(&planets[j], planets[i], dt);
    }
  }
}

// Print the positions of all planets
void printPlanets(Planet planets[], int num_planets) {
  for (int i = 0; i < num_planets; i++) {
    printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
  }
}

int main() {
  // Define the planets
  Planet planets[] = {
    initPlanet(1e24, 0, 0, 0, 0),
    initPlanet(1e21, 1e11, 0, 0, 1e3),
    initPlanet(1e21, -1e11, 0, 0, -1e3),
  };

  int num_planets = sizeof(planets) / sizeof(planets[0]);

  // Simulate the motion of the planets
  double dt = 1000; // Time step in seconds
  for (int i = 0; i < 10000; i++) {
    simulate(planets, num_planets, dt);
  }

  // Print the positions of the planets
  printPlanets(planets, num_planets);

  return 0;
}