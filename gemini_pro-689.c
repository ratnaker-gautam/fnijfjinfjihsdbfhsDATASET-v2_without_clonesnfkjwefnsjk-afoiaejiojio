//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 10
#define G 6.674e-11 // Gravitational constant in m^3 kg^-1 s^-2

typedef struct {
  double mass; // Mass in kg
  double radius; // Radius in m
  double x; // X position in m
  double y; // Y position in m
  double vx; // X velocity in m/s
  double vy; // Y velocity in m/s
} Planet;

void initializePlanets(Planet planets[NUM_PLANETS]) {
  // Initialize the planets with random masses, radii, and positions
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].mass = (double)rand() / RAND_MAX * 1e24; // Mass in kg
    planets[i].radius = (double)rand() / RAND_MAX * 1e8; // Radius in m
    planets[i].x = (double)rand() / RAND_MAX * 1e12; // X position in m
    planets[i].y = (double)rand() / RAND_MAX * 1e12; // Y position in m
    planets[i].vx = (double)rand() / RAND_MAX * 1e3; // X velocity in m/s
    planets[i].vy = (double)rand() / RAND_MAX * 1e3; // Y velocity in m/s
  }
}

void calculateForces(Planet planets[NUM_PLANETS]) {
  // Calculate the gravitational forces between all planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      // Calculate the distance between the two planets
      double dx = planets[i].x - planets[j].x;
      double dy = planets[i].y - planets[j].y;
      double distance = sqrt(dx * dx + dy * dy);

      // Calculate the force between the two planets
      double force = G * planets[i].mass * planets[j].mass / (distance * distance);

      // Calculate the direction of the force
      double angle = atan2(dy, dx);

      // Apply the force to the two planets
      planets[i].vx -= force * cos(angle) / planets[i].mass;
      planets[i].vy -= force * sin(angle) / planets[i].mass;
      planets[j].vx += force * cos(angle) / planets[j].mass;
      planets[j].vy += force * sin(angle) / planets[j].mass;
    }
  }
}

void updatePositions(Planet planets[NUM_PLANETS], double dt) {
  // Update the positions of all planets
  for (int i = 0; i < NUM_PLANETS; i++) {
    // Update the position
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
  }
}

void simulate(Planet planets[NUM_PLANETS], double dt, int numSteps) {
  // Simulate the planet gravity for a given number of steps
  for (int i = 0; i < numSteps; i++) {
    // Calculate the forces between all planets
    calculateForces(planets);

    // Update the positions of all planets
    updatePositions(planets, dt);
  }
}

void drawPlanets(Planet planets[NUM_PLANETS]) {
  // Draw the planets to the console
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
  }

  printf("\n");
}

int main() {
  // Initialize the planets
  Planet planets[NUM_PLANETS];
  initializePlanets(planets);

  // Simulate the planet gravity
  double dt = 1e3; // Time step in seconds
  int numSteps = 1000; // Number of simulation steps
  simulate(planets, dt, numSteps);

  // Draw the planets to the console
  drawPlanets(planets);

  return 0;
}