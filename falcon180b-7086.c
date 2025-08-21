//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11

typedef struct {
  double x, y, z;
} Vector;

typedef struct {
  double x, y, z;
  double vx, vy, vz;
} Particle;

void init(int n, Particle *p) {
  for (int i = 0; i < n; i++) {
    p[i].x = rand() % 1000;
    p[i].y = rand() % 1000;
    p[i].z = rand() % 1000;
    p[i].vx = 0;
    p[i].vy = 0;
    p[i].vz = 0;
  }
}

void force(int n, Particle *p, double m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      double dx = p[j].x - p[i].x;
      double dy = p[j].y - p[i].y;
      double dz = p[j].z - p[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double fx = G * m * dx / (r * r);
      double fy = G * m * dy / (r * r);
      double fz = G * m * dz / (r * r);
      p[i].vx += fx;
      p[i].vy += fy;
      p[i].vz += fz;
    }
  }
}

void move(int n, Particle *p, double dt) {
  for (int i = 0; i < n; i++) {
    p[i].x += p[i].vx * dt;
    p[i].y += p[i].vy * dt;
    p[i].z += p[i].vz * dt;
  }
}

void print(int n, Particle *p) {
  for (int i = 0; i < n; i++) {
    printf("%.2f %.2f %.2f\n", p[i].x, p[i].y, p[i].z);
  }
}

int main() {
  int n = 10;
  Particle p[n];
  init(n, p);
  double m = 1.0;
  double dt = 0.1;
  for (int i = 0; i < 100; i++) {
    force(n, p, m);
    move(n, p, dt);
    print(n, p);
  }
  return 0;
}