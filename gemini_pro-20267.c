//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Body;

Body bodies[] = {
  { 1.989e30, 0, 0, 0, 0, 0, 0 },  // Sun
  { 5.972e24, 0, 0, 0.1496e12, 0, 29.92e3, 0 },  // Mercury
  { 6.419e23, 0, 0, 0.2477e12, 0, 24.08e3, 0 },  // Venus
  { 5.685e24, 0, 0, 0.3844e12, 0, 21.87e3, 0 },  // Earth
  { 1.899e27, 0, 0, 0.5241e12, 0, 12.25e3, 0 },  // Mars
  { 9.548e27, 0, 0, 0.7785e12, 0, 4.741e3, 0 },  // Jupiter
  { 1.899e28, 0, 0, 1.082e12, 0, 1.632e3, 0 },  // Saturn
  { 5.69e26, 0, 0, 1.385e12, 0, 969, 0 },  // Uranus
  { 8.68e25, 0, 0, 1.533e12, 0, 682, 0 },  // Neptune
  { 1.31e22, 0, 0, 6.727e9, 0, 35.89e3, 0 },  // Moon
};

const int numBodies = sizeof(bodies) / sizeof(Body);

double G = 6.67e-11;
double dt = 86400;  // One day in seconds

void calculateForces() {
  for (int i = 0; i < numBodies; i++) {
    bodies[i].vx = 0;
    bodies[i].vy = 0;
    bodies[i].vz = 0;

    for (int j = 0; j < numBodies; j++) {
      if (i == j) continue;

      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double dz = bodies[j].z - bodies[i].z;

      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double force = G * bodies[i].mass * bodies[j].mass / (r * r * r);

      bodies[i].vx += force * dx / r;
      bodies[i].vy += force * dy / r;
      bodies[i].vz += force * dz / r;
    }
  }
}

void updatePositions() {
  for (int i = 0; i < numBodies; i++) {
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].z += bodies[i].vz * dt;
  }
}

void printPositions() {
  for (int i = 0; i < numBodies; i++) {
    printf("%lf %lf %lf\n", bodies[i].x, bodies[i].y, bodies[i].z);
  }
}

int main() {
  for (int i = 0; i < 1000; i++) {
    calculateForces();
    updatePositions();
    printPositions();
  }

  return 0;
}