//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Planet {
  double mass;
  double position[3];
  double velocity[3];
};

void printPlanet(struct Planet *planet) {
  printf("Planet:\n");
  printf("Mass: %f\n", planet->mass);
  printf("Position: (%f, %f, %f)\n", planet->position[0], planet->position[1], planet->position[2]);
  printf("Velocity: (%f, %f, %f)\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

void updatePlanet(struct Planet *planet, double dt) {
  // Update the planet's position
  for (int i = 0; i < 3; i++) {
    planet->position[i] += planet->velocity[i] * dt;
  }

  // Update the planet's velocity
  for (int i = 0; i < 3; i++) {
    planet->velocity[i] += planet->position[i] * dt;
  }
}

int main() {
  // Create the planets
  struct Planet planets[] = {
    {1000.0, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
    {100.0, {100.0, 0.0, 0.0}, {0.0, 100.0, 0.0}},
    {50.0, {0.0, 100.0, 0.0}, {100.0, 0.0, 0.0}}
  };

  // Set the time step
  double dt = 0.01;

  // Run the simulation for 100 steps
  for (int i = 0; i < 100; i++) {
    // Update the planets
    for (int j = 0; j < 3; j++) {
      updatePlanet(&planets[j], dt);
    }

    // Print the planets
    for (int j = 0; j < 3; j++) {
      printPlanet(&planets[j]);
    }

    printf("\n");
  }

  return 0;
}