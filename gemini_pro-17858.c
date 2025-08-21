//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
  double r;
} body;

body bodies[] = {
  {0, 0, 0, 0, 0, 0, 1.989e30, 6.95e8},
  {5.79e10, 0, 0, 0, -12.4e3, 0, 5.97e24, 6.37e6},
  {1.082e11, 0, 0, 0, -35e3, 0, 8.68e24, 3.63e6},
  {1.5e11, 0, 0, 0, -29.8e3, 0, 1.899e27, 6e7},
  {2.28e11, 0, 0, 0, -24e3, 0, 5.68e26, 2.5e7},
  {7.785e11, 0, 0, 0, -13.1e3, 0, 8.68e25, 6e7},
  {1.434e12, 0, 0, 0, -9.7e3, 0, 1.024e26, 2.5e7},
  {2.87e12, 0, 0, 0, -6.8e3, 0, 5.68e26, 2.5e7},
  {4.5e12, 0, 0, 0, 4.7e3, 0, 9.54e24, 7e5},
  {5.91e12, 0, 0, 0, -2.3e3, 0, 8.68e25, 6e7}
};

const int nbodies = sizeof(bodies) / sizeof(body);

void calculate_forces(body *bodies, int nbodies) {
  for (int i = 0; i < nbodies; i++) {
    bodies[i].vx = 0;
    bodies[i].vy = 0;
    bodies[i].vz = 0;
    for (int j = 0; j < nbodies; j++) {
      if (i != j) {
        double dx = bodies[j].x - bodies[i].x;
        double dy = bodies[j].y - bodies[i].y;
        double dz = bodies[j].z - bodies[i].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = 6.674e-11 * bodies[i].m * bodies[j].m / (r * r);
        bodies[i].vx += f * dx / r;
        bodies[i].vy += f * dy / r;
        bodies[i].vz += f * dz / r;
      }
    }
  }
}

void update_positions(body *bodies, int nbodies, double dt) {
  for (int i = 0; i < nbodies; i++) {
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].z += bodies[i].vz * dt;
  }
}

int main() {
  double dt = 86400;
  for (int i = 0; i < 1000; i++) {
    calculate_forces(bodies, nbodies);
    update_positions(bodies, nbodies, dt);
  }
  for (int i = 0; i < nbodies; i++) {
    printf("%d %e %e %e\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
  }
  return 0;
}