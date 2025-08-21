//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} CelestialObject;

int main() {
  CelestialObject sun = {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  CelestialObject earth = {"Earth", 5.97e24, 1.51e11, 0.0, 0.0, 0.0, 0.0, 0.0};
  CelestialObject moon = {"Moon", 7.34e22, 2.36e10, 0.0, 0.0, 0.0, 0.0, 0.0};

  double dt = 0.01;
  double t = 0.0;

  while (t < 60.0) {
    // Calculate acceleration due to gravity for each object
    double ax_sun = -G * (earth.mass + moon.mass) * (earth.x - sun.x) / sun.mass * sun.mass;
    double ay_sun = -G * (earth.mass + moon.mass) * (earth.y - sun.y) / sun.mass * sun.mass;
    double az_sun = -G * (earth.mass + moon.mass) * (earth.z - sun.z) / sun.mass * sun.mass;

    double ax_earth = -G * sun.mass * (sun.x - earth.x) / earth.mass * earth.mass;
    double ay_earth = -G * sun.mass * (sun.y - earth.y) / earth.mass * earth.mass;
    double az_earth = -G * sun.mass * (sun.z - earth.z) / earth.mass * earth.mass;

    double ax_moon = -G * sun.mass * (sun.x - moon.x) / moon.mass * moon.mass;
    double ay_moon = -G * sun.mass * (sun.y - moon.y) / moon.mass * moon.mass;
    double az_moon = -G * sun.mass * (sun.z - moon.z) / moon.mass * moon.mass;

    // Update position and velocity of each object
    sun.x += sun.vx * dt;
    sun.y += sun.vy * dt;
    sun.z += sun.vz * dt;

    earth.x += earth.vx * dt;
    earth.y += earth.vy * dt;
    earth.z += earth.vz * dt;

    moon.x += moon.vx * dt;
    moon.y += moon.vy * dt;
    moon.z += moon.vz * dt;

    t += dt;
  }

  // Print final positions of objects
  printf("Sun: (%f, %f, %f)\n", sun.x, sun.y, sun.z);
  printf("Earth: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
  printf("Moon: (%f, %f, %f)\n", moon.x, moon.y, moon.z);

  return 0;
}