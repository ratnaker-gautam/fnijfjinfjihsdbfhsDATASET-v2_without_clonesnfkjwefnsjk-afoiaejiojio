//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 10
#define SIMULATION_TIME 1000

typedef struct {
  double x, y;
  double vx, vy;
  double mass;
} Planet;

void initialize_planets(Planet *planets) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x = (double)rand() / RAND_MAX * 1000;
    planets[i].y = (double)rand() / RAND_MAX * 1000;
    planets[i].vx = (double)rand() / RAND_MAX * 10;
    planets[i].vy = (double)rand() / RAND_MAX * 10;
    planets[i].mass = (double)rand() / RAND_MAX * 100;
  }
}

void update_planets(Planet *planets, double dt) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    double fx = 0, fy = 0;
    for (int j = 0; j < NUM_PLANETS; j++) {
      if (i == j) continue;
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double r2 = dx * dx + dy * dy;
      double r = sqrt(r2);
      double f = planets[i].mass * planets[j].mass / (r2 * r);
      fx += f * dx / r;
      fy += f * dy / r;
    }
    planets[i].vx += fx * dt;
    planets[i].vy += fy * dt;
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
  }
}

int main() {
  srand(time(NULL));
  Planet planets[NUM_PLANETS];
  initialize_planets(planets);

  printf("Initial state:\n");
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: x=%f, y=%f, vx=%f, vy=%f, mass=%f\n", i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy, planets[i].mass);
  }

  for (int t = 0; t < SIMULATION_TIME; t++) {
    update_planets(planets, 0.01);
  }

  printf("Final state:\n");
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("Planet %d: x=%f, y=%f, vx=%f, vy=%f, mass=%f\n", i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy, planets[i].mass);
  }

  return 0;
}