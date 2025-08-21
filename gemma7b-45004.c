//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: funny
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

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

int main() {

  Planet earth = {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  Planet sun = {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

  double dt = 0.01;
  double t = 0.0;

  while (t < 60.0) {
    double ax_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
    double ay_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);
    double az_sun = G * earth.mass / sun.mass * (sun.x - earth.x) / (sun.x - earth.x) * (sun.y - earth.y) / (sun.y - earth.y) * (sun.z - earth.z) / (sun.z - earth.z);

    double ax_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - sun.z);
    double ay_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - sun.z);
    double az_earth = G * sun.mass / earth.mass * (earth.x - sun.x) / (earth.x - earth.x) * (earth.y - earth.y) / (earth.y - earth.y) * (earth.z - sun.z) / (earth.z - sun.z);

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

  return 0;
}