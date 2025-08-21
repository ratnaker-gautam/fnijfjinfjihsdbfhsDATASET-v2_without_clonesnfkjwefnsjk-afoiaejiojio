//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653

typedef struct CelestialObject {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} CelestialObject;

int main() {
  CelestialObject earth;
  earth.mass = 5.972e24;
  earth.x = 0;
  earth.y = 0;
  earth.z = 0;
  earth.vx = 0;
  earth.vy = 0;
  earth.vz = 0;

  CelestialObject moon;
  moon.mass = 7.348e22;
  moon.x = 3.844e8;
  moon.y = 0;
  moon.z = 0;
  moon.vx = 0;
  moon.vy = 0;
  moon.vz = 0.01;

  double G = 6.674e-11;
  double dt = 0.01;

  for (int i = 0; i < 1000; i++) {
    double ax_earth = G * moon.mass / earth.mass * (moon.x - earth.x) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);
    double ay_earth = G * moon.mass / earth.mass * (moon.y - earth.y) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);
    double az_earth = G * moon.mass / earth.mass * (moon.z - earth.z) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);

    double ax_moon = G * earth.mass / moon.mass * (earth.x - moon.x) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);
    double ay_moon = G * earth.mass / moon.mass * (earth.y - moon.y) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);
    double az_moon = G * earth.mass / moon.mass * (earth.z - moon.z) / (earth.x - moon.x) * (earth.y - moon.y) / (earth.y - moon.y);

    earth.vx += ax_earth * dt;
    earth.vy += ay_earth * dt;
    earth.vz += az_earth * dt;

    moon.vx += ax_moon * dt;
    moon.vy += ay_moon * dt;
    moon.vz += az_moon * dt;

    moon.x += moon.vx * dt;
    moon.y += moon.vy * dt;
    moon.z += moon.vz * dt;

    printf("Moon's position: (%f, %f, %f)\n", moon.x, moon.y, moon.z);
  }

  return 0;
}