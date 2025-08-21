//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex data type
typedef double complex cplx;

// Define the function to generate a complex sinusoid
cplx generate_sinusoid(double f, double t, double A) {
  return A * cexp(2 * M_PI * I * f * t);
}

// Define the function to compute the DFT
void DFT(cplx *x, int N, cplx *X) {
  for (int k = 0; k < N; k++) {
    X[k] = 0;
    for (int n = 0; n < N; n++) {
      X[k] += x[n] * cexp(-2 * M_PI * I * k * n / N);
    }
  }
}

// Define the function to compute the IDFT
void IDFT(cplx *X, int N, cplx *x) {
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
  double f = 100; // Frequency (Hz)
  double t = 0; // Time (s)
  double A = 1; // Amplitude

  // Define the number of samples
  int N = 1024;

  // Generate the complex sinusoid
  cplx *x = malloc(N * sizeof(cplx));
  for (int n = 0; n < N; n++) {
    x[n] = generate_sinusoid(f, t, A);
    t += 1 / (N * f);
  }

  // Compute the DFT
  cplx *X = malloc(N * sizeof(cplx));
  DFT(x, N, X);

  // Compute the IDFT
  cplx *y = malloc(N * sizeof(cplx));
  IDFT(X, N, y);

  // Print the original sinusoid
  printf("Original sinusoid:\n");
  for (int n = 0; n < N; n++) {
    printf("%f + %fi\n", creal(x[n]), cimag(x[n]));
  }

  // Print the DFT
  printf("DFT:\n");
  for (int k = 0; k < N; k++) {
    printf("%f + %fi\n", creal(X[k]), cimag(X[k]));
  }

  // Print the IDFT
  printf("IDFT:\n");
  for (int n = 0; n < N; n++) {
    printf("%f + %fi\n", creal(y[n]), cimag(y[n]));
  }

  // Free the allocated memory
  free(x);
  free(X);
  free(y);

  return 0;
}