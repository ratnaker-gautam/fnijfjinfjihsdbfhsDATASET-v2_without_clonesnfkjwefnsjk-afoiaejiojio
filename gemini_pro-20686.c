//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the sampling rate
#define Fs 1000

// Define the number of samples
#define N 512

// Define the cutoff frequency
#define Fc 50

// Create a function to generate a sine wave
double sine(double t, double f) {
  return sin(2 * M_PI * f * t);
}

// Create a function to generate a square wave
double square(double t, double f) {
  return (t < 1.0 / (2 * f)) ? 1.0 : 0.0;
}

// Create a function to generate a triangle wave
double triangle(double t, double f) {
  return fabs(sin(2 * M_PI * f * t));
}

// Create a function to generate a sawtooth wave
double sawtooth(double t, double f) {
  return 2 * (t - 1.0 / (2 * f)) / (1.0 / f);
}

// Create a function to apply a low-pass filter to a signal
double lowpass(double x, double y, double a) {
  return y + a * (x - y);
}

// Create a function to apply a high-pass filter to a signal
double highpass(double x, double y, double a) {
  return x - a * (x - y);
}

// Create a function to plot a signal
void plot(double *x, int n) {
  for (int i = 0; i < n; i++) {
    printf("%f\n", x[i]);
  }
}

int main() {
  // Create a signal
  double x[N];
  for (int i = 0; i < N; i++) {
    x[i] = sine(i / Fs, Fc);
  }

  // Apply a low-pass filter to the signal
  double y[N];
  for (int i = 0; i < N; i++) {
    y[i] = lowpass(x[i], y[i - 1], 0.5);
  }

  // Apply a high-pass filter to the signal
  double z[N];
  for (int i = 0; i < N; i++) {
    z[i] = highpass(x[i], z[i - 1], 0.5);
  }

  // Plot the original signal
  printf("Original signal:\n");
  plot(x, N);

  // Plot the low-pass filtered signal
  printf("\nLow-pass filtered signal:\n");
  plot(y, N);

  // Plot the high-pass filtered signal
  printf("\nHigh-pass filtered signal:\n");
  plot(z, N);

  return 0;
}