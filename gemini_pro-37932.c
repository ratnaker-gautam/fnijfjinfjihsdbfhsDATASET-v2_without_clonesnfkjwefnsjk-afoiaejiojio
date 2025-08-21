//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define dt 0.0001 // Time step (seconds)
#define num_planets 10 // Number of planets

// A planet is defined by its mass, position, and velocity
struct Planet {
  double mass;
  double pos[3]; // Position (x, y, z)
  double vel[3]; // Velocity (dx/dt, dy/dt, dz/dt)
};

// Initialize the planets
void initialize_planets(struct Planet planets[]) {
  // Set the mass of each planet
  planets[0].mass = 1.0; // Sun
  for (int i = 1; i < num_planets; i++) { // Planets
    planets[i].mass = 0.000001;
  }

  // Set the initial position and velocity of each planet
  // Sun
  planets[0].pos[0] = 0.0;
  planets[0].pos[1] = 0.0;
  planets[0].pos[2] = 0.0;
  planets[0].vel[0] = 0.0;
  planets[0].vel[1] = 0.0;
  planets[0].vel[2] = 0.0;
  // Planets
  for (int i = 1; i < num_planets; i++) {
    planets[i].pos[0] = (double)i * 10.0; // Random position (x)
    planets[i].pos[1] = 0.0; // Random position (y)
    planets[i].pos[2] = 0.0; // Random position (z)
    planets[i].vel[0] = 0.0; // Random velocity (dx/dt)
    planets[i].vel[1] = 0.0; // Random velocity (dy/dt)
    planets[i].vel[2] = 0.0; // Random velocity (dz/dt)
  }
}

// Calculate the gravitational force between two planets
void calculate_force(struct Planet planets[], int i, int j, double force[]) {
  // Calculate the distance between the two planets
  double dx = planets[j].pos[0] - planets[i].pos[0];
  double dy = planets[j].pos[1] - planets[i].pos[1];
  double dz = planets[j].pos[2] - planets[i].pos[2];
  double distance = sqrt(dx * dx + dy * dy + dz * dz);

  // Calculate the gravitational force
  double f = G * planets[i].mass * planets[j].mass / (distance * distance);

  // Calculate the direction of the force
  force[0] = f * dx / distance;
  force[1] = f * dy / distance;
  force[2] = f * dz / distance;
}

// Update the position and velocity of the planets
void update_planets(struct Planet planets[]) {
  // Calculate the gravitational force between each pair of planets
  for (int i = 0; i < num_planets; i++) {
    for (int j = i + 1; j < num_planets; j++) {
      double force[3];
      calculate_force(planets, i, j, force);

      // Update the acceleration of each planet
      planets[i].vel[0] += force[0] / planets[i].mass * dt;
      planets[i].vel[1] += force[1] / planets[i].mass * dt;
      planets[i].vel[2] += force[2] / planets[i].mass * dt;
      planets[j].vel[0] += -force[0] / planets[j].mass * dt;
      planets[j].vel[1] += -force[1] / planets[j].mass * dt;
      planets[j].vel[2] += -force[2] / planets[j].mass * dt;
    }
  }

  // Update the position of each planet
  for (int i = 0; i < num_planets; i++) {
    planets[i].pos[0] += planets[i].vel[0] * dt;
    planets[i].pos[1] += planets[i].vel[1] * dt;
    planets[i].pos[2] += planets[i].vel[2] * dt;
  }
}

// Main function
int main() {
  // Initialize the planets
  struct Planet planets[num_planets];
  initialize_planets(planets);

  // Simulate the planet motion
  for (int i = 0; i < 100000; i++) {
    update_planets(planets);
  }

  // Print the final positions of the planets
  for (int i = 0; i < num_planets; i++) {
    printf("Planet %d: (%f, %f, %f)\n", i, planets[i].pos[0], planets[i].pos[1], planets[i].pos[2]);
  }

  return 0;
}