//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000
#define WIDTH 100
#define HEIGHT 100

double x[N], y[N], vx[N], vy[N], m[N];
int r[N], g[N], b[N];

void init() {
  int i;
  for (i = 0; i < N; i++) {
    x[i] = (double)rand() / RAND_MAX * WIDTH;
    y[i] = (double)rand() / RAND_MAX * HEIGHT;
    vx[i] = (double)rand() / RAND_MAX * 2 - 1;
    vy[i] = (double)rand() / RAND_MAX * 2 - 1;
    m[i] = (double)rand() / RAND_MAX * 10;
    r[i] = rand() % 256;
    g[i] = rand() % 256;
    b[i] = rand() % 256;
  }
}

void update() {
  int i, j;
  for (i = 0; i < N; i++) {
    x[i] += vx[i];
    y[i] += vy[i];
    if (x[i] < 0) {
      x[i] = 0;
      vx[i] = -vx[i];
    } else if (x[i] > WIDTH) {
      x[i] = WIDTH;
      vx[i] = -vx[i];
    }
    if (y[i] < 0) {
      y[i] = 0;
      vy[i] = -vy[i];
    } else if (y[i] > HEIGHT) {
      y[i] = HEIGHT;
      vy[i] = -vy[i];
    }
    for (j = i + 1; j < N; j++) {
      double dx = x[i] - x[j];
      double dy = y[i] - y[j];
      double dist = sqrt(dx * dx + dy * dy);
      if (dist < 10) {
        double force = m[i] * m[j] / dist / dist;
        double fx = force * dx / dist;
        double fy = force * dy / dist;
        vx[i] += fx / m[i];
        vy[i] += fy / m[i];
        vx[j] -= fx / m[j];
        vy[j] -= fy / m[j];
      }
    }
  }
}

void draw() {
  int i;
  for (i = 0; i < N; i++) {
    printf("<circle cx=\"%f\" cy=\"%f\" r=\"5\" fill=\"rgb(%d,%d,%d)\" />\n", x[i], y[i], r[i], g[i], b[i]);
  }
}

int main() {
  srand(time(NULL));
  init();
  while (1) {
    update();
    draw();
  }
  return 0;
}