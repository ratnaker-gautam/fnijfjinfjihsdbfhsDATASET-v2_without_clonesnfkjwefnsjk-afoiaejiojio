//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>

#define PI 3.14159

#define G 6.674e-11 // Gravitational constant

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
  CelestialBody earth;
  earth.mass = 5.972e24;
  earth.x = 0.0;
  earth.y = 0.0;
  earth.z = 0.0;
  earth.vx = 0.0;
  earth.vy = 0.0;
  earth.vz = 0.0;

  CelestialBody sun;
  sun.mass = 1.989e30;
  sun.x = 0.0;
  sun.y = 0.0;
  sun.z = 0.0;
  sun.vx = 0.0;
  sun.vy = 0.0;
  sun.vz = 0.0;

  double dt = 0.01; // Time step

  for (int t = 0; t < 1000; t++) { // Simulation time
    // Calculate acceleration of earth due to sun's gravity
    double ax_sun = G * sun.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - sun.z) * earth.mass;
    double ay_sun = G * sun.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - sun.z) * earth.mass;
    double az_sun = G * sun.mass * (earth.x - sun.x) / (earth.x - sun.x) * (earth.y - sun.y) / (earth.y - sun.y) * (earth.z - sun.z) / (earth.z - sun.z) * earth.mass;

    // Calculate acceleration of sun due to earth's gravity
    double ax_earth = G * earth.mass * (sun.x - sun.x) / (sun.x - sun.x) * (sun.y - sun.y) / (sun.y - sun.y) * (sun.z - sun.z) / (sun.z - sun.z) * sun.mass;
    double ay_earth = G * earth.mass * (sun.x - sun.x) / (sun.x - sun.x) * (sun.y - sun.y) / (sun.y - sun.y) * (sun.z - sun.z) / (sun.z - sun.z) * sun.mass;
    double az_earth = G * earth.mass * (sun.x - sun.x) / (sun.x - sun.x) * (sun.y - sun.y) / (sun.y - sun.y) * (sun.z - sun.z) / (sun.z - sun.z) * sun.mass;

    // Update positions and velocities of earth and sun
    earth.x += ax_sun * dt * earth.vx;
    earth.y += ay_sun * dt * earth.vy;
    earth.z += az_sun * dt * earth.vz;
    sun.x += ax_earth * dt * sun.vx;
    sun.y += ay_earth * dt * sun.vy;
    sun.z += az_earth * dt * sun.vz;

    // Print positions of earth and sun
    printf("Earth: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
    printf("Sun: (%f, %f, %f)\n", sun.x, sun.y, sun.z);
  }

  return 0;
}