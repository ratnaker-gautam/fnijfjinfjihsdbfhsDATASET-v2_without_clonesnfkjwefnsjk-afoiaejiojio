//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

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

Planet planets[NUM_PLANETS] = {
  {"Sun", 3e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mercury", 1e30, -1.52e11, 0.0, 0.0, 29.7, 0.0, 0.0},
  {"Venus", 4.8e30, -2.24e11, 0.0, 0.0, 23.0, 0.0, 0.0},
  {"Earth", 5.97e24, -3.56e11, 0.0, 0.0, 0.0, 29.7, 0.0},
  {"Mars", 0.64e24, -4.83e11, 0.0, 0.0, 0.0, 24.0, 0.0},
  {"Jupiter", 5.9e24, -5.20e11, 0.0, 0.0, 13.0, 0.0, 0.0},
  {"Saturn", 5.8e24, -6.03e11, 0.0, 0.0, 9.0, 0.0, 0.0},
  {"Uranus", 1.0e24, -7.20e11, 0.0, 0.0, 0.0, 11.0, 0.0}
};

int main() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x = planets[i].x * 1e3;
    planets[i].y = planets[i].y * 1e3;
    planets[i].z = planets[i].z * 1e3;
  }

  for (int i = 0; i < 1000; i++) {
    for (int j = 0; j < NUM_PLANETS; j++) {
      double ax = 0.0;
      double ay = 0.0;
      double az = 0.0;

      for (int k = 0; k < NUM_PLANETS; k++) {
        if (k != j) {
          double dx = planets[k].x - planets[j].x;
          double dy = planets[k].y - planets[j].y;
          double dz = planets[k].z - planets[j].z;
          double distance = sqrt(dx * dx + dy * dy + dz * dz);

          ax += (dx / distance) * planets[k].mass;
          ay += (dy / distance) * planets[k].mass;
          az += (dz / distance) * planets[k].mass;
        }
      }

      planets[j].vx += ax * 0.01;
      planets[j].vy += ay * 0.01;
      planets[j].vz += az * 0.01;
    }

    for (int j = 0; j < NUM_PLANETS; j++) {
      planets[j].x += planets[j].vx * 0.01;
      planets[j].y += planets[j].vy * 0.01;
      planets[j].z += planets[j].vz * 0.01;
    }
  }

  return 0;
}