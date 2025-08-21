//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 5
#define GRAVITY_CONST 6.67408e-11
#define TIME_STEP 0.1
#define MAX_DISTANCE 1000000

struct planet {
  double mass;
  double x, y, z;
  double vx, vy, vz;
};

void init_planets(struct planet planets[], int n) {
  int i;
  for (i = 0; i < n; i++) {
    planets[i].mass = (double)rand() / (double)RAND_MAX * 100;
    planets[i].x = (double)rand() / (double)RAND_MAX * 2 * MAX_DISTANCE - MAX_DISTANCE;
    planets[i].y = (double)rand() / (double)RAND_MAX * 2 * MAX_DISTANCE - MAX_DISTANCE;
    planets[i].z = (double)rand() / (double)RAND_MAX * 2 * MAX_DISTANCE - MAX_DISTANCE;
    planets[i].vx = 0;
    planets[i].vy = 0;
    planets[i].vz = 0;
  }
}

void update_velocities(struct planet planets[], int n) {
  int i, j;
  double Fx, Fy, Fz;
  double dx, dy, dz;
  double dist;
  for (i = 0; i < n; i++) {
    for (j = i + 1; j < n; j++) {
      dx = planets[j].x - planets[i].x;
      dy = planets[j].y - planets[i].y;
      dz = planets[j].z - planets[i].z;
      dist = sqrt(dx * dx + dy * dy + dz * dz);
      Fx = GRAVITY_CONST * planets[j].mass * dx / (dist * dist);
      Fy = GRAVITY_CONST * planets[j].mass * dy / (dist * dist);
      Fz = GRAVITY_CONST * planets[j].mass * dz / (dist * dist);
      planets[i].vx += Fx * TIME_STEP;
      planets[i].vy += Fy * TIME_STEP;
      planets[i].vz += Fz * TIME_STEP;
      planets[j].vx -= Fx * TIME_STEP;
      planets[j].vy -= Fy * TIME_STEP;
      planets[j].vz -= Fz * TIME_STEP;
    }
  }
}

void update_positions(struct planet planets[], int n) {
  int i;
  for (i = 0; i < n; i++) {
    planets[i].x += planets[i].vx * TIME_STEP;
    planets[i].y += planets[i].vy * TIME_STEP;
    planets[i].z += planets[i].vz * TIME_STEP;
  }
}

void print_planets(struct planet planets[], int n) {
  int i;
  printf("Planet Positions:\n");
  for (i = 0; i < n; i++) {
    printf("%d: (%.2f, %.2f, %.2f)\n", i, planets[i].x, planets[i].y, planets[i].z);
  }
}

int main() {
  struct planet planets[NUM_PLANETS];
  int i;
  srand(time(NULL));
  init_planets(planets, NUM_PLANETS);
  for (i = 0; i < 1000; i++) {
    update_velocities(planets, NUM_PLANETS);
    update_positions(planets, NUM_PLANETS);
  }
  print_planets(planets, NUM_PLANETS);
  return 0;
}