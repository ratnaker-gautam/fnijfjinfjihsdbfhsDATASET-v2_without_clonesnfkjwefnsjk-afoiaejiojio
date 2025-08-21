//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10000
#define dt 0.01
#define G 6.674e-11

typedef struct {
  double m;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} particle;

particle p[N];

void initialize() {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    p[i].m = 1e3;
    p[i].x = (rand() % 1000) - 500;
    p[i].y = (rand() % 1000) - 500;
    p[i].z = (rand() % 1000) - 500;
    p[i].vx = 0;
    p[i].vy = 0;
    p[i].vz = 0;
  }
}

void calculateForces() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = p[i].x - p[j].x;
      double dy = p[i].y - p[j].y;
      double dz = p[i].z - p[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * p[i].m * p[j].m / (r * r * r);
      p[i].vx += f * dx / p[i].m * dt;
      p[i].vy += f * dy / p[i].m * dt;
      p[i].vz += f * dz / p[i].m * dt;
      p[j].vx -= f * dx / p[j].m * dt;
      p[j].vy -= f * dy / p[j].m * dt;
      p[j].vz -= f * dz / p[j].m * dt;
    }
  }
}

void updatePositions() {
  for (int i = 0; i < N; i++) {
    p[i].x += p[i].vx * dt;
    p[i].y += p[i].vy * dt;
    p[i].z += p[i].vz * dt;
  }
}

void printPositions() {
  for (int i = 0; i < N; i++) {
    printf("%d %f %f %f\n", i, p[i].x, p[i].y, p[i].z);
  }
}

int main() {
  initialize();
  for (int i = 0; i < 10000; i++) {
    calculateForces();
    updatePositions();
  }
  printPositions();
  return 0;
}