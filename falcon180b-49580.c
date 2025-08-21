//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define N 10
#define dt 0.01
#define r0 6371e3

double m[N]; // mass of each planet
double x[N]; // x-coordinate of each planet
double y[N]; // y-coordinate of each planet
double vx[N]; // x-velocity of each planet
double vy[N]; // y-velocity of each planet

void init() {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    m[i] = rand() % 1000;
    x[i] = rand() % 2000 - 1000;
    y[i] = rand() % 2000 - 1000;
    vx[i] = rand() % 100 - 50;
    vy[i] = rand() % 100 - 50;
  }
}

void calc_forces() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i!= j) {
        double dx = x[j] - x[i];
        double dy = y[j] - y[i];
        double r = sqrt(dx * dx + dy * dy);
        double F = G * m[i] * m[j] / (r * r);
        vx[i] -= dx * F / r;
        vy[i] -= dy * F / r;
      }
    }
  }
}

void update() {
  for (int i = 0; i < N; i++) {
    x[i] += vx[i] * dt;
    y[i] += vy[i] * dt;
  }
}

void draw() {
  for (int i = 0; i < N; i++) {
    printf("%.2f %.2f\n", x[i], y[i]);
  }
}

int main() {
  init();
  while (1) {
    calc_forces();
    update();
    draw();
  }
  return 0;
}