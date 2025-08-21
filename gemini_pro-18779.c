//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_PLANETS 10

typedef struct {
  double x;
  double y;
  double z;
  double mass;
  double velocity_x;
  double velocity_y;
  double velocity_z;
} planet;

void create_universe(planet planets[]) {
  int i;
  for (i = 0; i < NUM_PLANETS; i++) {
    planets[i].x = rand() % 1000;
    planets[i].y = rand() % 1000;
    planets[i].z = rand() % 1000;
    planets[i].mass = rand() % 100;
    planets[i].velocity_x = 0.;
    planets[i].velocity_y = 0.;
    planets[i].velocity_z = 0.;
  }
}

void update_positions(planet planets[]) {
  int i, j;
  double dx, dy, dz, distance, force;
  for (i = 0; i < NUM_PLANETS; i++) {
    for (j = 0; j < NUM_PLANETS; j++) {
      if (i == j) {
        continue;
      }
      dx = planets[i].x - planets[j].x;
      dy = planets[i].y - planets[j].y;
      dz = planets[i].z - planets[j].z;
      distance = sqrt(dx * dx + dy * dy + dz * dz);
      force = planets[j].mass / (distance * distance);
      planets[i].velocity_x += force * dx;
      planets[i].velocity_y += force * dy;
      planets[i].velocity_z += force * dz;
    }
    planets[i].x += planets[i].velocity_x;
    planets[i].y += planets[i].velocity_y;
    planets[i].z += planets[i].velocity_z;
  }
}

int main() {
  planet planets[NUM_PLANETS];
  int i;
  srand(time(NULL));
  create_universe(planets);
  for (i = 0; i < 1000; i++) {
    update_positions(planets);
  }
  return 0;
}