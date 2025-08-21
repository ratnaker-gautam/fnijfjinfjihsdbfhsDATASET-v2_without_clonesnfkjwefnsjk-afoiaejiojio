//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define PI 3.14159265358979323846

int main() {
  // Initialize variables
  int i, j;
  double x[N], y[N], x_fft[N], y_fft[N];
  double w[N], w_fft[N];
  double sum = 0.0;
  double scale = 1.0;

  // Generate sine wave
  for (i = 0; i < N; i++) {
    x[i] = sin(2 * PI * 50 * i / N);
    y[i] = x[i] + 0.5 * sin(2 * PI * 120 * i / N);
  }

  // Compute FFT
  for (i = 0; i < N; i++) {
    w[i] = 2 * PI * i / N;
    w_fft[i] = 2 * PI * i / N;
  }

  for (i = 0; i < N / 2; i++) {
    for (j = 0; j < N / 2; j++) {
      sum += x[j] * cos(w[i] * j) + y[j] * cos(w_fft[i] * j);
    }
  }

  for (i = 0; i < N / 2; i++) {
    x_fft[i] = sum * scale;
    y_fft[i] = 0.0;
    for (j = 0; j < N / 2; j++) {
      x_fft[i] += x[j] * cos(w[i] * j) - y[j] * sin(w[i] * j);
      y_fft[i] += x[j] * sin(w[i] * j) + y[j] * cos(w[i] * j);
    }
    x_fft[i] /= N / 2;
    y_fft[i] /= N / 2;
  }

  // Print FFT results
  printf("Original Signal:\n");
  for (i = 0; i < N; i++) {
    printf("%lf ", x[i]);
  }
  printf("\n");

  printf("FFT of Signal:\n");
  for (i = 0; i < N / 2; i++) {
    printf("%lf ", x_fft[i]);
  }
  printf("\n");

  printf("FFT of Signal:\n");
  for (i = 0; i < N / 2; i++) {
    printf("%lf ", y_fft[i]);
  }
  printf("\n");

  return 0;
}