//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  double x, y;
} point;

typedef struct {
  double mass;
  point pos, vel;
} body;

body init_body(double mass, double x, double y, double vx, double vy) {
  body b;
  b.mass = mass;
  b.pos.x = x;
  b.pos.y = y;
  b.vel.x = vx;
  b.vel.y = vy;
  return b;
}

void update_velocities(body *bodies, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (i == j) continue;
      double dx = bodies[i].pos.x - bodies[j].pos.x;
      double dy = bodies[i].pos.y - bodies[j].pos.y;
      double dist = sqrt(dx * dx + dy * dy);
      if (dist == 0) continue;
      double force = bodies[i].mass * bodies[j].mass / (dist * dist);
      double ax = force * dx / dist;
      double ay = force * dy / dist;
      bodies[i].vel.x += ax * bodies[j].mass / bodies[i].mass;
      bodies[i].vel.y += ay * bodies[j].mass / bodies[i].mass;
    }
  }
}

void update_positions(body *bodies, int n, double dt) {
  for (int i = 0; i < n; i++) {
    bodies[i].pos.x += bodies[i].vel.x * dt;
    bodies[i].pos.y += bodies[i].vel.y * dt;
  }
}

int main() {
  int n = 8;
  body bodies[n];
  bodies[0] = init_body(1.989e30, 0, 0, 0, 0);
  bodies[1] = init_body(5.972e24, 1.496e11, 0, 0, 30000);
  bodies[2] = init_body(4.869e24, 2.279e11, 0, 0, 24000);
  bodies[3] = init_body(6.421e23, 2.486e11, 0, 0, 23000);
  bodies[4] = init_body(1.899e27, 4.497e11, 0, 0, 13000);
  bodies[5] = init_body(5.685e26, 7.785e11, 0, 0, 9500);
  bodies[6] = init_body(8.683e25, 1.434e12, 0, 0, 6800);
  bodies[7] = init_body(1.024e26, 2.871e12, 0, 0, 5400);

  double time = 365.25 * 24 * 3600;
  double dt = 600;
  for (int t = 0; t < time; t += dt) {
    update_velocities(bodies, n);
    update_positions(bodies, n, dt);
    printf("%d", t);
    for (int i = 0; i < n; i++) {
      printf(" %.15f %.15f", bodies[i].pos.x, bodies[i].pos.y);
    }
    printf("\n");
  }

  return 0;
}