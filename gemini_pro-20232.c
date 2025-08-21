//GEMINI-pro DATASET v1.0 Category: Digital signal processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define PI 3.14159265358979323846

// Function prototypes
double sinc(double x);
double hamming(double x);
double hann(double x);

// Main function
int main() {
  // Create a signal
  int N = 1000;
  double dt = 0.001;
  double t[N];
  double x[N];
  for (int n = 0; n < N; n++) {
    t[n] = n * dt;
    x[n] = sinc(2 * PI * 100 * t[n]);
  }

  // Apply a Hamming window
  for (int n = 0; n < N; n++) {
    x[n] *= hamming(n / (N - 1));
  }

  // Apply a Hann window
  for (int n = 0; n < N; n++) {
    x[n] *= hann(n / (N - 1));
  }

  // Plot the signal
  FILE *fp = fopen("signal.dat", "w");
  for (int n = 0; n < N; n++) {
    fprintf(fp, "%f %f\n", t[n], x[n]);
  }
  fclose(fp);

  return 0;
}

// Sinc function
double sinc(double x) {
  if (x == 0) {
    return 1;
  } else {
    return sin(x) / x;
  }
}

// Hamming window function
double hamming(double x) {
  return 0.54 - 0.46 * cos(2 * PI * x);
}

// Hann window function
double hann(double x) {
  return 0.5 - 0.5 * cos(2 * PI * x);
}