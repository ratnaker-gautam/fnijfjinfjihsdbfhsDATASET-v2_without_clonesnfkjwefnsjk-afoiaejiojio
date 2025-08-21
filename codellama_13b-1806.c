//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

typedef struct {
  double x, y, z;
} Vector3;

typedef struct {
  double mass;
  Vector3 pos, vel, acc;
} Body;

void integrate(Body *bodies, int n, double dt) {
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      Vector3 r = {bodies[j].pos.x - bodies[i].pos.x,
                   bodies[j].pos.y - bodies[i].pos.y,
                   bodies[j].pos.z - bodies[i].pos.z};
      double r2 = r.x * r.x + r.y * r.y + r.z * r.z;
      double r3 = sqrt(r2);
      double F = G * bodies[i].mass * bodies[j].mass / r3;
      Vector3 F_dir = {F * r.x / r3, F * r.y / r3, F * r.z / r3};
      bodies[i].acc.x += F_dir.x;
      bodies[i].acc.y += F_dir.y;
      bodies[i].acc.z += F_dir.z;
      bodies[j].acc.x -= F_dir.x;
      bodies[j].acc.y -= F_dir.y;
      bodies[j].acc.z -= F_dir.z;
    }
  }

  for (int i = 0; i < n; i++) {
    bodies[i].vel.x += bodies[i].acc.x * dt;
    bodies[i].vel.y += bodies[i].acc.y * dt;
    bodies[i].vel.z += bodies[i].acc.z * dt;
    bodies[i].pos.x += bodies[i].vel.x * dt;
    bodies[i].pos.y += bodies[i].vel.y * dt;
    bodies[i].pos.z += bodies[i].vel.z * dt;
    bodies[i].acc.x = 0;
    bodies[i].acc.y = 0;
    bodies[i].acc.z = 0;
  }
}

int main() {
  srand(time(NULL));

  int n = 100;
  Body bodies[n];

  for (int i = 0; i < n; i++) {
    bodies[i].mass = 1000 + rand() % 1000;
    bodies[i].pos.x = rand() % 100;
    bodies[i].pos.y = rand() % 100;
    bodies[i].pos.z = rand() % 100;
    bodies[i].vel.x = 0;
    bodies[i].vel.y = 0;
    bodies[i].vel.z = 0;
    bodies[i].acc.x = 0;
    bodies[i].acc.y = 0;
    bodies[i].acc.z = 0;
  }

  double dt = 0.01;
  double t = 0;
  while (t < 100) {
    integrate(bodies, n, dt);
    t += dt;
  }

  for (int i = 0; i < n; i++) {
    printf("%f %f %f\n", bodies[i].pos.x, bodies[i].pos.y, bodies[i].pos.z);
  }

  return 0;
}