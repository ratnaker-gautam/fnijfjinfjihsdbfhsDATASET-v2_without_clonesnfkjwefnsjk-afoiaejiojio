//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

typedef struct {
  double x, y, z;
  double vx, vy, vz;
  double mass;
} Body;

void simulate(Body *bodies, int num_bodies, double time_step) {
  for (int i = 0; i < num_bodies; i++) {
    Body *body = &bodies[i];

    for (int j = 0; j < num_bodies; j++) {
      if (i == j) continue;

      Body *other = &bodies[j];

      double dx = other->x - body->x;
      double dy = other->y - body->y;
      double dz = other->z - body->z;

      double dist = sqrt(dx*dx + dy*dy + dz*dz);

      double force = G * body->mass * other->mass / dist / dist;

      body->vx += force * dx / other->mass * time_step;
      body->vy += force * dy / other->mass * time_step;
      body->vz += force * dz / other->mass * time_step;
    }
  }
}

int main() {
  Body bodies[3] = {
    { 10, 0, 0, 0, 0, 0, 1 },
    { 0, 10, 0, 0, 0, 0, 1 },
    { 0, 0, 10, 0, 0, 0, 1 }
  };

  double time_step = 0.01;

  for (int i = 0; i < 10000; i++) {
    simulate(bodies, 3, time_step);
  }

  for (int i = 0; i < 3; i++) {
    printf("Body %d: x=%f, y=%f, z=%f, vx=%f, vy=%f, vz=%f\n", i, bodies[i].x, bodies[i].y, bodies[i].z, bodies[i].vx, bodies[i].vy, bodies[i].vz);
  }

  return 0;
}