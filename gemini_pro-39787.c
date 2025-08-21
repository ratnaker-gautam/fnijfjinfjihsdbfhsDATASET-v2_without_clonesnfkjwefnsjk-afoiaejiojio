//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: sophisticated
#include <complex.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  double *real;
  double *imag;
  size_t size;
} ComplexArray;

ComplexArray *dft(ComplexArray *x) {
  size_t n = x->size;
  ComplexArray *X = malloc(sizeof(ComplexArray));
  X->real = malloc(n * sizeof(double));
  X->imag = malloc(n * sizeof(double));
  X->size = n;
  for (size_t k = 0; k < n; k++) {
    X->real[k] = 0;
    X->imag[k] = 0;
    for (size_t m = 0; m < n; m++) {
      double cos_theta = cos(2 * M_PI * k * m / n);
      double sin_theta = sin(2 * M_PI * k * m / n);
      X->real[k] += x->real[m] * cos_theta - x->imag[m] * sin_theta;
      X->imag[k] += x->real[m] * sin_theta + x->imag[m] * cos_theta;
    }
  }
  return X;
}

ComplexArray *idft(ComplexArray *X) {
  size_t n = X->size;
  ComplexArray *x = malloc(sizeof(ComplexArray));
  x->real = malloc(n * sizeof(double));
  x->imag = malloc(n * sizeof(double));
  x->size = n;
  for (size_t m = 0; m < n; m++) {
    x->real[m] = 0;
    x->imag[m] = 0;
    for (size_t k = 0; k < n; k++) {
      double cos_theta = cos(2 * M_PI * k * m / n);
      double sin_theta = sin(2 * M_PI * k * m / n);
      x->real[m] += X->real[k] * cos_theta + X->imag[k] * sin_theta;
      x->imag[m] -= X->real[k] * sin_theta - X->imag[k] * cos_theta;
    }
    x->real[m] /= n;
    x->imag[m] /= n;
  }
  return x;
}

int main() {
  size_t n = 1024;
  double *time = malloc(n * sizeof(double));
  double *signal = malloc(n * sizeof(double));
  for (size_t i = 0; i < n; i++) {
    time[i] = i / (double)(n - 1);
    signal[i] = sin(2 * M_PI * 100 * time[i]);
  }
  ComplexArray *X = dft(signal);
  ComplexArray *x = idft(X);
  for (size_t i = 0; i < n; i++) {
    printf("%f %f %f\n", time[i], signal[i], x->real[i]);
  }
  free(time);
  free(signal);
  free(X->real);
  free(X->imag);
  free(X);
  free(x->real);
  free(x->imag);
  free(x);
  return 0;
}