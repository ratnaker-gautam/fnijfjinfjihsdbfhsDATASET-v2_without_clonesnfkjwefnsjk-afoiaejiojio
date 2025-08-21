//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1024

// Calculate the DFT of a real-valued signal
void dft(double *x, double *X, int n) {
  for (int k = 0; k < n; k++) {
    X[k] = 0;
    for (int j = 0; j < n; j++) {
      X[k] += x[j] * cos(2 * M_PI * k * j / n);
    }
  }
}

// Calculate the IDFT of a complex-valued signal
void idft(double *X, double *x, int n) {
  for (int j = 0; j < n; j++) {
    x[j] = 0;
    for (int k = 0; k < n; k++) {
      x[j] += X[k] * cos(2 * M_PI * k * j / n);
    }
    x[j] /= n;
  }
}

// Generate a sine wave
void generate_sine_wave(double *x, int n, double f) {
  for (int i = 0; i < n; i++) {
    x[i] = sin(2 * M_PI * f * i / n);
  }
}

// Plot the magnitude of the DFT
void plot_dft(double *X, int n) {
  for (int k = 0; k < n; k++) {
    printf("%f\n", sqrt(X[k] * X[k]));
  }
}

int main() {
  double x[N], X[N];

  // Generate a sine wave
  generate_sine_wave(x, N, 100);

  // Calculate the DFT
  dft(x, X, N);

  // Plot the magnitude of the DFT
  plot_dft(X, N);

  return 0;
}