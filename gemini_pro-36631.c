//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: complex
#include <complex.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1024

int main() {
  // Generate a complex signal
  double f = 100.0;
  double fs = 1000.0;
  double t = 0.0;
  complex double x[N];
  for (int i = 0; i < N; i++) {
    x[i] = cexp(2 * M_PI * I * f * t);
    t += 1.0 / fs;
  }

  // Perform a Fast Fourier Transform (FFT)
  fft(x, N);

  // Compute the magnitude spectrum
  double magnitude[N];
  for (int i = 0; i < N; i++) {
    magnitude[i] = cabs(x[i]);
  }

  // Find the peak frequency
  int peak_index = 0;
  for (int i = 1; i < N; i++) {
    if (magnitude[i] > magnitude[peak_index]) {
      peak_index = i;
    }
  }
  double peak_frequency = ((double)peak_index / N) * fs;

  // Print the peak frequency
  printf("Peak frequency: %.2f Hz\n", peak_frequency);

  return 0;
}

void fft(complex double *x, int n) {
  if (n == 1) {
    return;
  }
  complex double wn = cexp(-2 * M_PI * I / n);
  complex double w = 1.0;
  for (int i = 0; i < n / 2; i++) {
    complex double temp = x[i];
    x[i] = temp + w * x[i + n / 2];
    x[i + n / 2] = temp - w * x[i + n / 2];
    w *= wn;
  }
  fft(x, n / 2);
  fft(x + n / 2, n / 2);
}