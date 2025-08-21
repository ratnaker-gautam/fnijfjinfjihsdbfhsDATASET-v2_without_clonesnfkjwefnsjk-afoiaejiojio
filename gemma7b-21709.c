//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Planet {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

int main() {
  Planet planets[3] = {
    {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 5.972e24, 1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.643e24, -2.48e11, 0.0, 0.0, 0.0, 0.0, 0.0}
  };

  double dt = 0.01;
  double t = 0.0;

  for (int i = 0; i < 1000; i++) {
    for (int j = 0; j < 3; j++) {
      for (int k = 0; k < 3; k++) {
        if (j != k) {
          double dx = planets[j].x - planets[k].x;
          double dy = planets[j].y - planets[k].y;
          double dz = planets[j].z - planets[k].z;
          double distance = sqrt(dx * dx + dy * dy + dz * dz);
          double force = G * planets[j].mass * planets[k].mass / distance * distance;
          double acceleration = force / planets[k].mass;
          planets[k].vx += acceleration * dx / distance * dt;
          planets[k].vy += acceleration * dy / distance * dt;
          planets[k].vz += acceleration * dz / distance * dt;
        }
      }
    }

    t += dt;
  }

  for (int i = 0; i < 3; i++) {
    printf("%s's position at time %f: (%.2f, %.2f, %.2f)\n", planets[i].name, t, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}