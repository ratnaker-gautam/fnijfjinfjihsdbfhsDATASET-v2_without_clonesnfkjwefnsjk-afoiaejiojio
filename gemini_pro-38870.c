//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 10

typedef struct {
  double m;
  double r;
  double v;
} body;

body bodies[N];

void init() {
  bodies[0].m = 1e30;
  bodies[0].r = 0;
  bodies[0].v = 0;

  bodies[1].m = 1e24;
  bodies[1].r = 1e11;
  bodies[1].v = 3e4;

  bodies[2].m = 1e23;
  bodies[2].r = 2e11;
  bodies[2].v = 2e4;

  bodies[3].m = 1e22;
  bodies[3].r = 3e11;
  bodies[3].v = 1e4;

  bodies[4].m = 1e21;
  bodies[4].r = 4e11;
  bodies[4].v = 5e3;

  bodies[5].m = 1e20;
  bodies[5].r = 5e11;
  bodies[5].v = 2e3;

  bodies[6].m = 1e19;
  bodies[6].r = 6e11;
  bodies[6].v = 1e3;

  bodies[7].m = 1e18;
  bodies[7].r = 7e11;
  bodies[7].v = 5e2;

  bodies[8].m = 1e17;
  bodies[8].r = 8e11;
  bodies[8].v = 2e2;

  bodies[9].m = 1e16;
  bodies[9].r = 9e11;
  bodies[9].v = 1e2;
}

void update() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = bodies[i].r - bodies[j].r;
      double dy = bodies[i].r - bodies[j].r;
      double dz = bodies[i].r - bodies[j].r;
      double d = sqrt(dx * dx + dy * dy + dz * dz);
      double f = (6.67e-11) * (bodies[i].m * bodies[j].m) / (d * d);
      double ax = f * dx / d;
      double ay = f * dy / d;
      double az = f * dz / d;
      bodies[i].v += ax * 1e-1;
      bodies[i].v += ay * 1e-1;
      bodies[i].v += az * 1e-1;
      bodies[j].v -= ax * 1e-1;
      bodies[j].v -= ay * 1e-1;
      bodies[j].v -= az * 1e-1;
    }
  }
}

void draw() {
  for (int i = 0; i < N; i++) {
    printf(".");
  }
}

int main() {
  init();
  while (1) {
    update();
    draw();
  }
  return 0;
}