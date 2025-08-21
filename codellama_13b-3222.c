//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
// Solar System Simulation

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structures
typedef struct {
  double x;
  double y;
  double z;
} Vector;

typedef struct {
  double mass;
  Vector position;
  Vector velocity;
  double radius;
} Planet;

// Functions
double distance(Vector v1, Vector v2) {
  return sqrt(pow(v1.x - v2.x, 2) + pow(v1.y - v2.y, 2) + pow(v1.z - v2.z, 2));
}

double force(Planet p1, Planet p2) {
  return (p1.mass * p2.mass) / distance(p1.position, p2.position);
}

void simulate(Planet *planets, int n, double dt) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i != j) {
        Vector F = {force(planets[i], planets[j]), 0, 0};
        planets[i].velocity.x += F.x / planets[i].mass * dt;
        planets[i].velocity.y += F.y / planets[i].mass * dt;
        planets[i].velocity.z += F.z / planets[i].mass * dt;
      }
    }
    planets[i].position.x += planets[i].velocity.x * dt;
    planets[i].position.y += planets[i].velocity.y * dt;
    planets[i].position.z += planets[i].velocity.z * dt;
  }
}

int main() {
  // Initialize planets
  Planet planets[] = {
    {1.0, {0, 0, 0}, {0, 0, 0}, 1.0},
    {2.0, {10, 0, 0}, {0, 0, 0}, 2.0},
    {3.0, {0, 10, 0}, {0, 0, 0}, 3.0},
    {4.0, {0, 0, 10}, {0, 0, 0}, 4.0}
  };

  // Simulate
  double dt = 0.01;
  for (int i = 0; i < 1000; i++) {
    simulate(planets, 4, dt);
    printf("Time: %f\n", i * dt);
    for (int j = 0; j < 4; j++) {
      printf("Planet %d: x=%f, y=%f, z=%f\n", j, planets[j].position.x, planets[j].position.y, planets[j].position.z);
    }
  }

  return 0;
}