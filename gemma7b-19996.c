//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

typedef struct CelestialBody {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} CelestialBody;

CelestialBody bodies[] = {
  {"Sun", 998000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mercury", 0.055, -1.52e11, 0.0, 0.0, -4.8e3, 0.0, 0.0},
  {"Venus", 0.815, -1.51e11, 0.0, 0.0, -4.0e3, 0.0, 0.0},
  {"Earth", 0.055, -1.51e11, 0.0, 0.0, -4.8e3, 0.0, 0.0},
  {"Mars", 0.048, -1.51e11, 0.0, 0.0, -2.4e3, 0.0, 0.0}
};

int main() {
  double timestep = 0.01;
  double t = 0;

  for (int i = 0; i < 100000; i++) {
    t += timestep;

    for (int j = 0; j < 5; j++) {
      double ax = 0.0;
      double ay = 0.0;
      double az = 0.0;

      for (int k = 0; k < 5; k++) {
        if (k != j) {
          double dx = bodies[j].x - bodies[k].x;
          double dy = bodies[j].y - bodies[k].y;
          double dz = bodies[j].z - bodies[k].z;

          double distance = sqrt(dx * dx + dy * dy + dz * dz);

          ax += (bodies[k].mass * dx) / distance / distance;
          ay += (bodies[k].mass * dy) / distance / distance;
          az += (bodies[k].mass * dz) / distance / distance;
        }
      }

      bodies[j].vx += ax * timestep;
      bodies[j].vy += ay * timestep;
      bodies[j].vz += az * timestep;

      bodies[j].x += bodies[j].vx * timestep;
      bodies[j].y += bodies[j].vy * timestep;
      bodies[j].z += bodies[j].vz * timestep;
    }

    // Print the positions of the planets
    for (int j = 0; j < 5; j++) {
      printf("%s: (%f, %f, %f)\n", bodies[j].name, bodies[j].x, bodies[j].y, bodies[j].z);
    }

    printf("\n");
  }

  return 0;
}