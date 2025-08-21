//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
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

void calculate_gravity(CelestialBody *body1, CelestialBody *body2) {
  double dx = body2->x - body1->x;
  double dy = body2->y - body1->y;
  double dz = body2->z - body1->z;

  double distance = sqrt(dx * dx + dy * dy + dz * dz);

  double force = G * body2->mass * body1->mass / distance * distance;

  body1->vx += force * dx / body1->mass;
  body1->vy += force * dy / body1->mass;
  body1->vz += force * dz / body1->mass;
}

int main() {
  CelestialBody body1 = {
    .mass = 1e3,
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0,
  };

  CelestialBody body2 = {
    .mass = 1e2,
    .x = 1,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0,
  };

  int time = 0;

  while (time < 1000) {
    calculate_gravity(&body1, &body2);

    body1.x += body1.vx * time / 1000.0;
    body1.y += body1.vy * time / 1000.0;
    body1.z += body1.vz * time / 1000.0;

    time++;
  }

  printf("The position of body1 after 1000 steps:\n");
  printf("x: %.2f, y: %.2f, z: %.2f\n", body1.x, body1.y, body1.z);

  return 0;
}