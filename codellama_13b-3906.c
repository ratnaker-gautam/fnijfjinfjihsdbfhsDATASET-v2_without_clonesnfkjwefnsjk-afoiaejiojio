//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
// Planets.c

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  float x, y, z;
  float vx, vy, vz;
  float mass;
} Planet;

Planet planets[] = {
  {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0},
  {0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0},
  {0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0},
  {1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0},
  {0.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0},
  {1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0},
  {1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 1.0}
};

const int num_planets = sizeof(planets) / sizeof(Planet);

float dist(Planet p1, Planet p2) {
  return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y) + (p1.z - p2.z) * (p1.z - p2.z));
}

float gravity(Planet p1, Planet p2) {
  return p1.mass * p2.mass / dist(p1, p2);
}

void simulate(int steps) {
  for (int i = 0; i < num_planets; i++) {
    Planet p1 = planets[i];
    float ax = 0.0, ay = 0.0, az = 0.0;
    for (int j = 0; j < num_planets; j++) {
      if (i == j) continue;
      Planet p2 = planets[j];
      float F = gravity(p1, p2);
      ax += F * (p2.x - p1.x) / dist(p1, p2);
      ay += F * (p2.y - p1.y) / dist(p1, p2);
      az += F * (p2.z - p1.z) / dist(p1, p2);
    }
    p1.vx += ax * 0.1;
    p1.vy += ay * 0.1;
    p1.vz += az * 0.1;
    p1.x += p1.vx * 0.1;
    p1.y += p1.vy * 0.1;
    p1.z += p1.vz * 0.1;
    planets[i] = p1;
  }
}

int main() {
  for (int i = 0; i < 100; i++) {
    simulate(1);
    for (int j = 0; j < num_planets; j++) {
      printf("Planet %d: (%f, %f, %f) (%f, %f, %f)\n", j, planets[j].x, planets[j].y, planets[j].z, planets[j].vx, planets[j].vy, planets[j].vz);
    }
  }
  return 0;
}