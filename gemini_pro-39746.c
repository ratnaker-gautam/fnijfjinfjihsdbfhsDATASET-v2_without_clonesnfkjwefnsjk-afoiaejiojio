//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_BODIES 9
#define G 6.674e-11
#define DT 1e3

typedef struct {
  double mass;
  double x, y, z;
  double vx, vy, vz;
} Body;

Body bodies[NUM_BODIES] = {
  {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
  {3.302e23, -5.79e10, 0, 0, 0, 12220, 0}, // Mercury
  {4.869e24, -1.082e11, 0, 0, 0, 29780, 0}, // Venus
  {5.972e24, -1.496e11, 0, 0, 0, 30747, 0}, // Earth
  {6.419e23, -1.871e11, 0, 0, 0, 24077, 0}, // Mars
  {1.899e27, -2.746e11, 0, 0, 0, 13070, 0}, // Jupiter
  {5.685e26, -3.444e11, 0, 0, 0, 9676, 0}, // Saturn
  {8.683e25, -4.545e11, 0, 0, 0, 6835, 0}, // Uranus
  {1.024e26, -5.759e11, 0, 0, 0, 5436, 0} // Neptune
};

void updatePositions() {
  for (int i = 0; i < NUM_BODIES; i++) {
    Body *body = &bodies[i];
    for (int j = 0; j < NUM_BODIES; j++) {
      if (i == j) {
        continue;
      }
      Body *otherBody = &bodies[j];
      double dx = otherBody->x - body->x;
      double dy = otherBody->y - body->y;
      double dz = otherBody->z - body->z;
      double r = sqrt(dx*dx + dy*dy + dz*dz);
      double force = G * body->mass * otherBody->mass / (r*r);
      body->vx += force * dx / r * DT;
      body->vy += force * dy / r * DT;
      body->vz += force * dz / r * DT;
    }
    body->x += body->vx * DT;
    body->y += body->vy * DT;
    body->z += body->vz * DT;
  }
}

int main() {
  int numSteps = 100000;
  for (int i = 0; i < numSteps; i++) {
    updatePositions();
  }
  for (int i = 0; i < NUM_BODIES; i++) {
    Body *body = &bodies[i];
    printf("Body %d: (%.2e, %.2e, %.2e)\n", i, body->x, body->y, body->z);
  }
  return 0;
}