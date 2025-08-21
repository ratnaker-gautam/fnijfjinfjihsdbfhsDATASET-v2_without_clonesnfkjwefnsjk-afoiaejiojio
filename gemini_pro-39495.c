//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the number of samples
#define N 1024

// Define the sampling frequency
#define Fs 1000

// Define the signal frequency
#define F 100

// Generate a sine wave
double *generate_sine_wave(double f, double fs, int n) {
  double *x = malloc(n * sizeof(double));
  for (int i = 0; i < n; i++) {
    x[i] = sin(2 * M_PI * f * i / fs);
  }
  return x;
}

// Generate a cosine wave
double *generate_cosine_wave(double f, double fs, int n) {
  double *x = malloc(n * sizeof(double));
  for (int i = 0; i < n; i++) {
    x[i] = cos(2 * M_PI * f * i / fs);
  }
  return x;
}

// Compute the DFT of a signal
double *compute_dft(double *x, int n) {
  double *X = malloc(n * sizeof(double));
  for (int k = 0; k < n; k++) {
    X[k] = 0;
    for (int i = 0; i < n; i++) {
      X[k] += x[i] * exp(-2 * M_PI * k * i / n);
    }
  }
  return X;
}

// Compute the IDFT of a signal
double *compute_idft(double *X, int n) {
  double *x = malloc(n * sizeof(double));
  for (int i = 0; i < n; i++) {
    x[i] = 0;
    for (int k = 0; k < n; k++) {
      x[i] += X[k] * exp(2 * M_PI * k * i / n);
    }
    x[i] /= n;
  }
  return x;
}

// Plot the magnitude of the DFT
void plot_dft_magnitude(double *X, int n) {
  for (int k = 0; k < n; k++) {
    printf("%d %f\n", k, cabs(X[k]));
  }
}

// Plot the phase of the DFT
void plot_dft_phase(double *X, int n) {
  for (int k = 0; k < n; k++) {
    printf("%d %f\n", k, carg(X[k]));
  }
}

int main() {
  // Generate a sine wave
  double *x = generate_sine_wave(F, Fs, N);

  // Compute the DFT of the sine wave
  double *X = compute_dft(x, N);

  // Plot the magnitude of the DFT
  plot_dft_magnitude(X, N);

  // Plot the phase of the DFT
  plot_dft_phase(X, N);

  // Compute the IDFT of the DFT
  double *y = compute_idft(X, N);

  // Plot the original sine wave and the reconstructed sine wave
  for (int i = 0; i < N; i++) {
    printf("%d %f %f\n", i, x[i], y[i]);
  }

  // Free the allocated memory
  free(x);
  free(X);
  free(y);

  return 0;
}