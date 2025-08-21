//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <complex.h>

// generate a random complex signal
void gen_signal(complex double *x, int N) {
  for (int i = 0; i < N; i++) {
    x[i] = (double)rand() / (double)RAND_MAX +
      ((double)rand() / (double)RAND_MAX) * I;
  }
}

// compute the DFT of a complex signal
void DFT(complex double *x, complex double *X, int N) {
  for (int k = 0; k < N; k++) {
    X[k] = 0.0;
    for (int n = 0; n < N; n++) {
      X[k] += x[n] * cexp(-2.0 * M_PI * I * k * n / N);
    }
  }
}

// compute the IDFT of a complex signal
void IDFT(complex double *X, complex double *x, int N) {
  for (int n = 0; n < N; n++) {
    x[n] = 0.0;
    for (int k = 0; k < N; k++) {
      x[n] += X[k] * cexp(2.0 * M_PI * I * k * n / N);
    }
  }
}

// compute the power spectrum of a complex signal
void power_spectrum(complex double *X, double *P, int N) {
  for (int k = 0; k < N; k++) {
    P[k] = creal(X[k] * conj(X[k]));
  }
}

// plot the power spectrum of a complex signal
void plot_power_spectrum(double *P, int N) {
  for (int k = 0; k < N; k++) {
    printf("%d %f\n", k, P[k]);
  }
}

int main() {
  // number of samples
  int N = 1024;

  // generate a random complex signal
  complex double *x = malloc(N * sizeof(complex double));
  gen_signal(x, N);

  // compute the DFT of the signal
  complex double *X = malloc(N * sizeof(complex double));
  DFT(x, X, N);

  // compute the power spectrum of the signal
  double *P = malloc(N * sizeof(double));
  power_spectrum(X, P, N);

  // plot the power spectrum of the signal
  plot_power_spectrum(P, N);

  // free memory
  free(x);
  free(X);
  free(P);

  return 0;
}