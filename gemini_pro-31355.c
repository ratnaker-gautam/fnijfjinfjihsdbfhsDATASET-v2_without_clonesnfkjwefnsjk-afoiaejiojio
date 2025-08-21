//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: brave
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11
#define dt 0.01
#define N_BODIES 10

typedef struct {
  double m;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Body;

int main() {
  // Initialize the bodies
  Body bodies[N_BODIES];
  for (int i = 0; i < N_BODIES; i++) {
    bodies[i].m = rand() % 1000 + 1;
    bodies[i].x = rand() % 1000000 - 500000;
    bodies[i].y = rand() % 1000000 - 500000;
    bodies[i].z = rand() % 1000000 - 500000;
    bodies[i].vx = 0;
    bodies[i].vy = 0;
    bodies[i].vz = 0;
  }

  // Simulate the system
  for (int t = 0; t < 10000; t++) {
    // Calculate the forces on each body
    for (int i = 0; i < N_BODIES; i++) {
      for (int j = i + 1; j < N_BODIES; j++) {
        double dx = bodies[j].x - bodies[i].x;
        double dy = bodies[j].y - bodies[i].y;
        double dz = bodies[j].z - bodies[i].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * bodies[i].m * bodies[j].m / (r * r);
        bodies[i].vx -= f * dx / r;
        bodies[i].vy -= f * dy / r;
        bodies[i].vz -= f * dz / r;
        bodies[j].vx += f * dx / r;
        bodies[j].vy += f * dy / r;
        bodies[j].vz += f * dz / r;
      }
    }

    // Update the positions and velocities of each body
    for (int i = 0; i < N_BODIES; i++) {
      bodies[i].x += bodies[i].vx * dt;
      bodies[i].y += bodies[i].vy * dt;
      bodies[i].z += bodies[i].vz * dt;
    }
  }

  // Print the final positions of the bodies
  for (int i = 0; i < N_BODIES; i++) {
    printf("Body %d: (%f, %f, %f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
  }

  return 0;
}