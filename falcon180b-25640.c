//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

#define N 1000
#define STEP 0.01
#define TIME 1000
#define MASS 1.0

int main() {
  double x[N], y[N], vx[N], vy[N], ax[N], ay[N];
  double r[N], theta[N];
  int i, j, k;

  for (i = 0; i < N; i++) {
    x[i] = (double)rand() / RAND_MAX * 100.0;
    y[i] = (double)rand() / RAND_MAX * 100.0;
    vx[i] = (double)rand() / RAND_MAX * 10.0 - 5.0;
    vy[i] = (double)rand() / RAND_MAX * 10.0 - 5.0;
    ax[i] = 0.0;
    ay[i] = 0.0;
  }

  double dt = TIME / (double)N;

  for (k = 0; k < N; k++) {
    for (i = 0; i < N; i++) {
      r[i] = sqrt(pow(x[i] - x[k], 2.0) + pow(y[i] - y[k], 2.0));
      theta[i] = atan2(y[i] - y[k], x[i] - x[k]);
    }

    for (i = 0; i < N; i++) {
      ax[i] = 0.0;
      ay[i] = 0.0;
    }

    for (i = 0; i < N; i++) {
      if (r[i] > 0.0) {
        ax[i] += G * MASS * x[k] / pow(r[i], 3.0) * cos(theta[i]);
        ay[i] += G * MASS * y[k] / pow(r[i], 3.0) * sin(theta[i]);
      }
    }

    for (i = 0; i < N; i++) {
      vx[i] += ax[i] * dt;
      vy[i] += ay[i] * dt;
      x[i] += vx[i] * dt;
      y[i] += vy[i] * dt;
    }
  }

  return 0;
}