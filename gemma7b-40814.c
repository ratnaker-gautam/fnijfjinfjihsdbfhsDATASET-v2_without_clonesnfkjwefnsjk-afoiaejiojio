//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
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
  {"Mercury", 0.055, -1.5, 0.0, 0.0, 0.2, 0.0, 0.0},
  {"Venus", 0.81, -1.2, 0.0, 0.0, 0.0, 0.5, 0.0},
  {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mars", 0.105, 0.6, 0.0, 0.0, 0.0, -0.5, 0.0},
  {"Jupiter", 5.9e-3, -0.8, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Saturn", 5.6e-3, -0.6, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Uranus", 4.8e-3, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0},
  {"Neptune", 4.8e-3, 0.0, 0.0, 0.0, 0.0, 0.0, -0.0}
};

void simulate_solar_system(int num_steps) {
  for (int i = 0; i < num_steps; i++) {
    for (int j = 0; j < NUM_PLANETS; j++) {
      double ax = 0.0;
      double ay = 0.0;
      double az = 0.0;

      for (int k = 0; k < NUM_PLANETS; k++) {
        if (k != j) {
          double dx = planets[j].x - planets[k].x;
          double dy = planets[j].y - planets[k].y;
          double dz = planets[j].z - planets[k].z;

          double distance = sqrt(dx * dx + dy * dy + dz * dz);

          ax += (planets[k].mass / distance) * dx;
          ay += (planets[k].mass / distance) * dy;
          az += (planets[k].mass / distance) * dz;
        }
      }

      planets[j].vx += ax * 0.01;
      planets[j].vy += ay * 0.01;
      planets[j].vz += az * 0.01;

      planets[j].x += planets[j].vx * 0.01;
      planets[j].y += planets[j].vy * 0.01;
      planets[j].z += planets[j].vz * 0.01;
    }
  }
}

int main() {
  simulate_solar_system(1000);

  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%s: (%f, %f, %f) (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
  }

  return 0;
}