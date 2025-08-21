//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct {
  double x, y, z;
  double vx, vy, vz;
  double m;
} Body;

int main() {
  Body bodies[] = {
    {0, 0, 0, 0, 0, 0, 1e30},
    {5e10, 0, 0, 0, 2e4, 0, 5e24},
    {1e11, 0, 0, 0, -2e4, 0, 1e25},
    {1.5e11, 0, 0, 0, 0, 2e4, 9e24}
  };

  const double G = 6.674e-11;
  const double dt = 1e4;

  for (int t = 0; t < 1e6; t++) {
    for (int i = 1; i < 4; i++) {
      for (int j = 1; j < 4; j++) {
        if (i != j) {
          double dx = bodies[i].x - bodies[j].x;
          double dy = bodies[i].y - bodies[j].y;
          double dz = bodies[i].z - bodies[j].z;

          double r = sqrt(dx * dx + dy * dy + dz * dz);

          double f = G * bodies[i].m * bodies[j].m / (r * r);

          bodies[i].vx += f * dx / r * dt;
          bodies[i].vy += f * dy / r * dt;
          bodies[i].vz += f * dz / r * dt;
          
          bodies[j].vx -= f * dx / r * dt;
          bodies[j].vy -= f * dy / r * dt;
          bodies[j].vz -= f * dz / r * dt;
        }
      }
    }

    for (int i = 1; i < 4; i++) {
      bodies[i].x += bodies[i].vx * dt;
      bodies[i].y += bodies[i].vy * dt;
      bodies[i].z += bodies[i].vz * dt;
    }
  }

  for (int i = 1; i < 4; i++) {
    printf("%e %e %e\n", bodies[i].x, bodies[i].y, bodies[i].z);
  }

  return 0;
}