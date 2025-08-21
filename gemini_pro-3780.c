//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define complex type
typedef double complex complex_double;

// Define macros
#define PI 3.14159265358979323846
#define N 1024

// Define functions
complex_double* fft(complex_double* x, int n);
complex_double* ifft(complex_double* x, int n);

// Main function
int main() {
  // Generate a complex signal
  complex_double* x = malloc(N * sizeof(complex_double));
  for (int i = 0; i < N; i++) {
    x[i] = exp(2 * PI * i / N * 100);
  }

  // Perform FFT
  complex_double* X = fft(x, N);

  // Plot the magnitude of the FFT
  for (int i = 0; i < N; i++) {
    printf("%f\n", cabs(X[i]));
  }

  // Perform IFFT
  complex_double* y = ifft(X, N);

  // Plot the real part of the IFFT
  for (int i = 0; i < N; i++) {
    printf("%f\n", creal(y[i]));
  }

  // Free memory
  free(x);
  free(X);
  free(y);

  return 0;
}

// FFT function
complex_double* fft(complex_double* x, int n) {
  // Allocate memory for the output
  complex_double* X = malloc(n * sizeof(complex_double));

  // Compute the FFT
  for (int k = 0; k < n; k++) {
    for (int j = 0; j < n; j++) {
      X[k] += x[j] * exp(-2 * PI * I * j * k / n);
    }
  }

  // Return the output
  return X;
}

// IFFT function
complex_double* ifft(complex_double* X, int n) {
  // Allocate memory for the output
  complex_double* x = malloc(n * sizeof(complex_double));

  // Compute the IFFT
  for (int j = 0; j < n; j++) {
    for (int k = 0; k < n; k++) {
      x[j] += X[k] * exp(2 * PI * I * j * k / n);
    }
  }

  // Normalize the output
  for (int j = 0; j < n; j++) {
    x[j] /= n;
  }

  // Return the output
  return x;
}