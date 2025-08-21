//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: random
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
  Planet planets[] = {
    {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mercury", 0.055e24, -1.52e11, 2.48e11, 0.0, 4.80e3, -3.00e2, 0.0},
    {"Venus", 0.086e24, -2.06e11, 2.58e11, 0.0, -3.22e3, -2.60e2, 0.0},
    {"Earth", 0.059e24, -2.48e11, 2.82e11, 0.0, -2.40e3, -1.00e2, 0.0},
    {"Mars", 0.064e24, -2.21e11, 2.86e11, 0.0, -0.60e3, -1.80e2, 0.0}
  };

  for (int i = 0; i < 5; i++) {
    double acceleration_x = 0.0;
    double acceleration_y = 0.0;
    double acceleration_z = 0.0;

    for (int j = 0; j < 5; j++) {
      if (i != j) {
        double dx = planets[j].x - planets[i].x;
        double dy = planets[j].y - planets[i].y;
        double dz = planets[j].z - planets[i].z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double force = G * planets[j].mass * planets[i].mass / distance * distance;

        acceleration_x += force * dx / planets[i].mass;
        acceleration_y += force * dy / planets[i].mass;
        acceleration_z += force * dz / planets[i].mass;
      }
    }

    planets[i].vx += acceleration_x * 0.01;
    planets[i].vy += acceleration_y * 0.01;
    planets[i].vz += acceleration_z * 0.01;
  }

  for (int i = 0; i < 5; i++) {
    printf("%s: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}