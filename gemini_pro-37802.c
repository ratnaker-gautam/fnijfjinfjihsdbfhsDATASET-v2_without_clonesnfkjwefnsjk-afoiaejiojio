//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define NUM_BODIES 10
#define G 6.674e-11
#define DT 1e-3
#define SCALE 1e10

typedef struct {
  double mass;
  double pos[3];
  double vel[3];
} Body;

Body bodies[NUM_BODIES];

void init_bodies() {
  srand(time(NULL));
  for (int i = 0; i < NUM_BODIES; i++) {
    bodies[i].mass = (double)rand() / RAND_MAX * 1e24;
    for (int j = 0; j < 3; j++) {
      bodies[i].pos[j] = (double)rand() / RAND_MAX * 2e12;
      bodies[i].vel[j] = (double)rand() / RAND_MAX * 1e3;
    }
  }
}

void update_forces() {
  for (int i = 0; i < NUM_BODIES; i++) {
    for (int j = i + 1; j < NUM_BODIES; j++) {
      double dx = bodies[i].pos[0] - bodies[j].pos[0];
      double dy = bodies[i].pos[1] - bodies[j].pos[1];
      double dz = bodies[i].pos[2] - bodies[j].pos[2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * bodies[i].mass * bodies[j].mass / (r * r);
      bodies[i].vel[0] -= f * dx / r;
      bodies[i].vel[1] -= f * dy / r;
      bodies[i].vel[2] -= f * dz / r;
      bodies[j].vel[0] += f * dx / r;
      bodies[j].vel[1] += f * dy / r;
      bodies[j].vel[2] += f * dz / r;
    }
  }
}

void update_positions() {
  for (int i = 0; i < NUM_BODIES; i++) {
    for (int j = 0; j < 3; j++) {
      bodies[i].pos[j] += bodies[i].vel[j] * DT;
    }
  }
}

void print_bodies() {
  for (int i = 0; i < NUM_BODIES; i++) {
    printf("Body %d: ", i);
    for (int j = 0; j < 3; j++) {
      printf("%e ", bodies[i].pos[j]);
    }
    printf("\n");
  }
}

int main() {
  init_bodies();
  for (int i = 0; i < 1000; i++) {
    update_forces();
    update_positions();
    print_bodies();
  }
  return 0;
}