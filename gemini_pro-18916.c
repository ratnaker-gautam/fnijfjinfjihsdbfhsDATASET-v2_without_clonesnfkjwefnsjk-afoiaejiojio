//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef double complex cdouble;

// Define the function to generate a complex sinusoid
cdouble complex_sinusoid(double f, double t) {
  return cexp(2 * M_PI * I * f * t);
}

// Define the function to perform a discrete Fourier transform
void dft(cdouble *x, cdouble *X, int N) {
  for (int k = 0; k < N; k++) {
    X[k] = 0;
    for (int n = 0; n < N; n++) {
      X[k] += x[n] * cexp(-2 * M_PI * I * k * n / N);
    }
  }
}

// Define the function to perform an inverse discrete Fourier transform
void idft(cdouble *X, cdouble *x, int N) {
  for (int n = 0; n < N; n++) {
    x[n] = 0;
    for (int k = 0; k < N; k++) {
      x[n] += X[k] * cexp(2 * M_PI * I * k * n / N);
    }
    x[n] /= N;
  }
}

// Define the main function
int main() {
  // Define the parameters of the sinusoid
  double f = 1000; // Frequency in Hz
  double t = 0.1; // Time in seconds
  double dt = 0.001; // Sampling interval in seconds

  // Generate the complex sinusoid
  int N = (int) (t / dt);
  cdouble *x = (cdouble *) malloc(N * sizeof(cdouble));
  for (int n = 0; n < N; n++) {
    x[n] = complex_sinusoid(f, n * dt);
  }

  // Perform the DFT
  cdouble *X = (cdouble *) malloc(N * sizeof(cdouble));
  dft(x, X, N);

  // Perform the IDFT
  cdouble *y = (cdouble *) malloc(N * sizeof(cdouble));
  idft(X, y, N);

  // Plot the original and reconstructed signals
  for (int n = 0; n < N; n++) {
    printf("%f %f %f\n", n * dt, creal(x[n]), creal(y[n]));
  }

  // Free the allocated memory
  free(x);
  free(X);
  free(y);

  return 0;
}