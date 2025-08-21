//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
  double x;
  double y;
  double z;
} vector_t;

typedef struct {
  double mass;
  vector_t position;
  vector_t velocity;
} body_t;

const double G = 6.674e-11; // Gravitational constant
const double DT = 3600; // Timestep in seconds

int main() {
  // Initialize the bodies
  body_t bodies[] = {
    {1.989e30, {0, 0, 0}}, // Sun
    {5.972e24, {0, 0, -2e10}}, // Earth
    {1.899e27, {0, 0, 2e11}}, // Jupiter
    {5.685e26, {0, 0, -4e11}}, // Saturn
    {8.683e25, {0, 0, 6e11}}, // Uranus
    {1.024e26, {0, 0, -8e11}}, // Neptune
  };

  const int num_bodies = sizeof(bodies) / sizeof(body_t);

  // Simulate the solar system for 100 years
  for (int i = 0; i < 100 * 365 * 24; i++) {
    // Calculate the gravitational force on each body
    for (int j = 0; j < num_bodies; j++) {
      bodies[j].velocity.x += G * bodies[j].mass * (bodies[(j + 1) % num_bodies].position.x - bodies[j].position.x) / pow(pow(bodies[(j + 1) % num_bodies].position.x - bodies[j].position.x, 2) + pow(bodies[(j + 1) % num_bodies].position.y - bodies[j].position.y, 2) + pow(bodies[(j + 1) % num_bodies].position.z - bodies[j].position.z, 2), 1.5);
      bodies[j].velocity.y += G * bodies[j].mass * (bodies[(j + 1) % num_bodies].position.y - bodies[j].position.y) / pow(pow(bodies[(j + 1) % num_bodies].position.x - bodies[j].position.x, 2) + pow(bodies[(j + 1) % num_bodies].position.y - bodies[j].position.y, 2) + pow(bodies[(j + 1) % num_bodies].position.z - bodies[j].position.z, 2), 1.5);
      bodies[j].velocity.z += G * bodies[j].mass * (bodies[(j + 1) % num_bodies].position.z - bodies[j].position.z) / pow(pow(bodies[(j + 1) % num_bodies].position.x - bodies[j].position.x, 2) + pow(bodies[(j + 1) % num_bodies].position.y - bodies[j].position.y, 2) + pow(bodies[(j + 1) % num_bodies].position.z - bodies[j].position.z, 2), 1.5);
    }

    // Update the positions of the bodies
    for (int j = 0; j < num_bodies; j++) {
      bodies[j].position.x += bodies[j].velocity.x * DT;
      bodies[j].position.y += bodies[j].velocity.y * DT;
      bodies[j].position.z += bodies[j].velocity.z * DT;
    }
  }

  // Print the final positions of the bodies
  for (int i = 0; i < num_bodies; i++) {
    printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].position.x, bodies[i].position.y, bodies[i].position.z);
  }

  return 0;
}