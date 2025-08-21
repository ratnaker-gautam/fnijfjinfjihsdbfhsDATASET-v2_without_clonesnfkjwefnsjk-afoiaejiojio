//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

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

CelestialBody planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 0.2, 0, 0, 0.2, 0, 0},
  {"Venus", 0.815, 0.72, 0, 0, 0.08, 0, 0},
  {"Earth", 1.0, 1, 0, 0, 0, 0, 0},
  {"Mars", 0.643, 1.52, 0, 0, 0.04, 0, 0},
  {"Jupiter", 5.97e24, 5.20, 0, 0, 0.0, 0, 0},
  {"Saturn", 5.82e24, 9.54, 0, 0, 0.0, 0, 0},
  {"Uranus", 1.0e24, 19.2, 0, 0, 0.0, 0, 0},
  {"Neptune", 1.0e24, 24.8, 0, 0, 0.0, 0, 0}
};

void simulate_solar_system() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    double dt = 0.01;
    double acceleration_x = (planets[i].vx) / planets[i].mass;
    double acceleration_y = (planets[i].vy) / planets[i].mass;
    double acceleration_z = (planets[i].vz) / planets[i].mass;

    planets[i].x += acceleration_x * dt * dt;
    planets[i].y += acceleration_y * dt * dt;
    planets[i].z += acceleration_z * dt * dt;
  }

  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%s: x = %.2f, y = %.2f, z = %.2f\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
  }
}

int main() {
  simulate_solar_system();

  return 0;
}