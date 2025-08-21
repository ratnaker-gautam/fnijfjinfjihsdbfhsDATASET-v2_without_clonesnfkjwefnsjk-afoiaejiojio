//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: safe
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double dx;
  double dy;
  double dz;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Sun", 3e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mercury", 0.055, -2.2e11, -1.5e11, 0.0, -3.0e4, -1.0e4, 0.0},
  {"Venus", 0.815, -1.5e11, -2.0e11, 0.0, -2.0e4, -1.0e4, 0.0},
  {"Earth", 1.0, -1.0e11, -2.5e11, 0.0, -1.0e4, -1.0e4, 0.0},
  {"Mars", 0.105, -8.0e10, -2.5e11, 0.0, -1.0e4, -1.0e4, 0.0},
  {"Jupiter", 5.9e24, -5.2e10, -1.5e11, 0.0, -1.0e4, -1.0e4, 0.0},
  {"Saturn", 5.8e24, -1.2e10, -2.0e11, 0.0, -1.0e4, -1.0e4, 0.0},
  {"Uranus", 1.0e24, -2.8e10, -2.5e11, 0.0, -1.0e4, -1.0e4, 0.0}
};

void simulate_solar_system(int num_steps) {
  for (int i = 0; i < num_steps; i++) {
    for (int j = 0; j < NUM_PLANETS; j++) {
      double ax = 0.0;
      double ay = 0.0;
      double az = 0.0;

      for (int k = 0; k < NUM_PLANETS; k++) {
        if (j != k) {
          double dx = planets[k].x - planets[j].x;
          double dy = planets[k].y - planets[j].y;
          double dz = planets[k].z - planets[j].z;
          double distance = sqrt(dx * dx + dy * dy + dz * dz);

          ax += (dx / distance) * planets[k].mass;
          ay += (dy / distance) * planets[k].mass;
          az += (dz / distance) * planets[k].mass;
        }
      }

      planets[j].dx += ax * 0.01;
      planets[j].dy += ay * 0.01;
      planets[j].dz += az * 0.01;
    }

    for (int j = 0; j < NUM_PLANETS; j++) {
      planets[j].x += planets[j].dx * 0.01;
      planets[j].y += planets[j].dy * 0.01;
      planets[j].z += planets[j].dz * 0.01;
    }
  }
}

int main() {
  simulate_solar_system(1000);

  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%s: (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
  }

  return 0;
}