//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: mathematical
#include <math.h>
#include <complex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* Sample rate */
#define SR 44100

/* Block size */
#define BS 1024

/* Number of channels */
#define NC 2

/* Window function */
double hann(int n, int N) {
  return 0.5 * (1 - cos(2 * M_PI * n / (N - 1)));
}

/* DFT */
void dft(double complex *X, double complex *x, int N) {
  for (int k = 0; k < N; k++) {
    X[k] = 0;
    for (int n = 0; n < N; n++) {
      X[k] += x[n] * cexp(-2 * M_PI * I * k * n / N);
    }
  }
}

/* IDFT */
void idft(double complex *x, double complex *X, int N) {
  for (int n = 0; n < N; n++) {
    x[n] = 0;
    for (int k = 0; k < N; k++) {
      x[n] += X[k] * cexp(2 * M_PI * I * k * n / N) / N;
    }
  }
}

/* Convolution */
void conv(double complex *y, double complex *x, double complex *h, int N) {
  double complex *X = malloc(sizeof(double complex) * N);
  double complex *H = malloc(sizeof(double complex) * N);
  dft(X, x, N);
  dft(H, h, N);
  for (int k = 0; k < N; k++) {
    y[k] = X[k] * H[k];
  }
  idft(y, y, N);
  free(X);
  free(H);
}

/* Cross-correlation */
void xcorr(double complex *y, double complex *x, double complex *h, int N) {
  double complex *X = malloc(sizeof(double complex) * N);
  double complex *H = malloc(sizeof(double complex) * N);
  dft(X, x, N);
  dft(H, h, N);
  for (int k = 0; k < N; k++) {
    y[k] = X[k] * conj(H[k]);
  }
  idft(y, y, N);
  free(X);
  free(H);
}

/* Filtering */
void filter(double complex *y, double complex *x, double complex *h, int N) {
  double complex *Y = malloc(sizeof(double complex) * N);
  conv(Y, x, h, N);
  for (int n = 0; n < N; n++) {
    y[n] = Y[n] * y[n];
  }
  free(Y);
}

int main() {
  /* Input signal */
  double complex x[BS];
  for (int n = 0; n < BS; n++) {
    x[n] = sin(2 * M_PI * 100 * n / SR) + sin(2 * M_PI * 200 * n / SR);
  }

  /* Filter coefficients */
  double complex h[BS];
  for (int n = 0; n < BS; n++) {
    h[n] = hann(n, BS) * sin(2 * M_PI * 150 * n / SR);
  }

  /* Output signal */
  double complex y[BS];

  /* Convolution */
  conv(y, x, h, BS);

  /* Cross-correlation */
  double complex z[BS];
  xcorr(z, x, h, BS);

  /* Filtering */
  filter(y, x, h, BS);

  /* Write output signal to file */
  FILE *fp = fopen("output.wav", "wb");
  fwrite(y, sizeof(double complex), BS, fp);
  fclose(fp);

  return 0;
}