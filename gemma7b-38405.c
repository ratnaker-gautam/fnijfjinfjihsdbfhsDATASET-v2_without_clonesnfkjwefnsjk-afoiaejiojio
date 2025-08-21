//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 6.674e-11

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
  // Create an array of planets
  Planet planets[] = {
    {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Mars", 0.643e24, 1.52e11, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Jupiter", 9.54e24, 5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Saturn", 5.68e24, 9.54e11, 0.0, 0.0, 0.0, 0.0, 0.0}
  };

  // Simulate gravity between planets
  for (int i = 0; i < 4; i++) {
    for (int j = i; j < 4; j++) {
      if (i != j) {
        double dx = planets[j].x - planets[i].x;
        double dy = planets[j].y - planets[i].y;
        double dz = planets[j].z - planets[i].z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double force = GRAVITY * planets[i].mass * planets[j].mass / distance * distance;

        double ax = force * dx / planets[i].mass;
        double ay = force * dy / planets[i].mass;
        double az = force * dz / planets[i].mass;

        planets[i].vx += ax * 0.01;
        planets[i].vy += ay * 0.01;
        planets[i].vz += az * 0.01;
      }
    }
  }

  // Print the planets' positions and velocities
  for (int i = 0; i < 4; i++) {
    printf("%s: x = %.2lf, y = %.2lf, z = %.2lf, vx = %.2lf, vy = %.2lf, vz = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
  }

  return 0;
}