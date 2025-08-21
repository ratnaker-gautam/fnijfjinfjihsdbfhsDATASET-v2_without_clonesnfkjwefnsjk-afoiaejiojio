//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialBody {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} CelestialBody;

int main() {
  CelestialBody earth = {
    .mass = 5.972e24,
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0
  };

  CelestialBody sun = {
    .mass = 1.989e30,
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0
  };

  double dt = 0.01;
  double t = 0;
  int n_steps = 100000;

  for (int i = 0; i < n_steps; i++) {
    double ax_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
    double ay_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
    double az_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);

    double ax_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - earth.z);
    double ay_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - earth.z);
    double az_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - earth.z);

    earth.vx += ax_earth * dt;
    earth.vy += ay_earth * dt;
    earth.vz += az_earth * dt;

    sun.vx += ax_sun * dt;
    sun.vy += ay_sun * dt;
    sun.vz += az_sun * dt;

    earth.x += earth.vx * dt;
    earth.y += earth.vy * dt;
    earth.z += earth.vz * dt;

    sun.x += sun.vx * dt;
    sun.y += sun.vy * dt;
    sun.z += sun.vz * dt;

    t += dt;
  }

  printf("Time: %.2lf seconds\n", t);

  return 0;
}